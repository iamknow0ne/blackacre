// Unified input: keyboard, mouse buttons, gamepad, touch. Every action exposes held + pressed (buffered by the caller). Bindings live in opt.js
import { O, kb, gb, KB, GB } from './opt.js';
export const A = ['left', 'right', 'up', 'down', 'jump', 'melee', 'shoot', 'dash', 'hook', 'heal', 'swap', 'blade', 'map', 'pause', 'ok', 'back', 'lock', 'tabl', 'tabr'];
export const held = {}, pressed = {}, released = {}; const src = { k: {}, g: {}, t: {} }; export let device = 'k'; export const axis = { x: 0, y: 0 }; export const touch = { on: false, stick: null, btn: {} };
export const opt = { azerty: false, menu: true }; let layout = null, km = {}, gm = {};
// Enter, Escape, Backspace and (in menus) the arrows always work, whatever has been rebound
const FIX = { Escape: 'pause', Enter: 'ok', NumpadEnter: 'ok', Backspace: 'back' }, NAV = { ArrowLeft: 'left', ArrowRight: 'right', ArrowUp: 'up', ArrowDown: 'down', Tab: 'tabr', KeyE: 'tabr', KeyQ: 'tabl' }; export const locked = c => c in FIX;
export function bind() { km = {}; gm = {}; for (const a in KB) for (const c of kb(a)) if (c) (km[c] ||= []).push(a); for (const a in GB) for (const b of gb(a)) if (b >= 0) (gm[b] ||= []).push(a); }
// left and right modifiers count as one key; "M" is found by its letter because AZERTY keeps it elsewhere
const norm = e => { if (e.key && /^m$/i.test(e.key)) return 'KeyM'; const c = e.code || ''; if (c === 'KeyM') return 'Comma'; return c.replace(/^(Shift|Control|Alt|Meta)Right$/, '$1Left'); };
const acts = c => FIX[c] ? [FIX[c]] : opt.menu ? [...new Set([...(NAV[c] ? [NAV[c]] : []), ...(km[c] || []).filter(a => !(NAV[c] && a !== NAV[c] && /^(left|right|up|down)$/.test(NAV[c])))])] : km[c] || (c.startsWith('Arrow') && !Object.values(O.kb).flat().includes(c) ? [NAV[c]] : []);
let queue = []; const down = (s, a) => { if (!src[s][a]) queue.push(a); src[s][a] = 1; }, up = (s, a) => { src[s][a] = 0; };
let grab = null, live = {}; export function capture(kind, f) { grab = f ? { kind, f, wait: 1 } : null; } export const capturing = () => !!grab;
function keyDown(c, rep, e) { if (grab?.kind === 'k') { e?.preventDefault(); if (rep) return; const g = grab; grab = null; g.f(c); return; } const l = acts(c); if (!l.length) return; e?.preventDefault(); device = 'k'; if (!rep) { live[c] = l; for (const a of l) down('k', a); } }
function keyUp(c) { for (const a of live[c] || []) up('k', a); delete live[c]; }
export function init() {
  bind(); addEventListener('keydown', e => { if (e.metaKey || (e.ctrlKey && !grab && !km.ControlLeft)) return; keyDown(norm(e), e.repeat, e); }); addEventListener('keyup', e => keyUp(norm(e))); addEventListener('blur', () => { src.k = {}; src.t = {}; live = {}; });
  if (navigator.keyboard?.getLayoutMap) navigator.keyboard.getLayoutMap().then(m => { layout = m; opt.azerty = m.get('KeyQ') === 'a'; }).catch(() => { }); else opt.azerty = /^fr\b/.test(navigator.language) && !/CA|CH/.test(navigator.language);
}
export const mouse = (b, on) => on ? keyDown('Mouse' + b, false) : keyUp('Mouse' + b);
let gpPrev = {}, gp = null, bPrev = []; export let padId = '';
export function rumble(s, w, ms) { const v = O.vib; if (!v) return; if (device === 'g' && gp?.vibrationActuator) gp.vibrationActuator.playEffect?.('dual-rumble', { duration: ms, strongMagnitude: Math.min(1, s * v), weakMagnitude: Math.min(1, w * v) }).catch(() => { }); else if (device === 't' && navigator.vibrate && s * v > .35) navigator.vibrate(Math.min(40, ms / 3) * Math.min(1, v)); }
function pads() {
  gp = [...(navigator.getGamepads?.() || [])].find(p => p && p.connected && p.buttons.length > 9); if (!gp) return; padId = gp.id || ''; const b = i => gp.buttons[i]?.pressed || (gp.buttons[i]?.value > .4), x = gp.axes[0] || 0, y = gp.axes[1] || 0, dz = O.dead, dy = Math.max(dz, Math.min(.85, dz + .15));
  const now = gp.buttons.map((_, i) => !!b(i)); if (grab?.kind === 'g') { const i = now.findIndex((v, i) => v && !bPrev[i]); bPrev = now; if (i >= 0 && !grab.wait) { const g = grab; grab = null; device = 'g'; gpPrev = {}; for (const a of A) gpPrev[a] = true; g.f(i); } else if (!now.some(v => v)) grab.wait = 0; return; } bPrev = now;
  const n = { up: b(12) || y < -dy, down: b(13) || y > dy, left: b(14) || x < -dz, right: b(15) || x > dz, pause: b(9) }; if (opt.menu) { n.ok = b(0); n.back = b(1); n.tabl = b(4); n.tabr = b(5); if (gb('map').some(b)) n.map = true; } else { for (const i in gm) if (b(+i)) for (const a of gm[i]) n[a] = true; }
  for (const k of A) { if (n[k] && !gpPrev[k]) { device = 'g'; down('g', k); } else if (!n[k] && gpPrev[k]) up('g', k); } gpPrev = n;
}
export function tset(a, v) { device = 't'; if (a === 'any') return; v ? down('t', a) : up('t', a); }
export function poll() { pads(); for (const a of A) { const h = !!(src.k[a] || src.g[a] || src.t[a]); released[a] = held[a] && !h; pressed[a] = false; held[a] = h; } for (const a of queue) pressed[a] = true; queue = []; axis.x = (held.right ? 1 : 0) - (held.left ? 1 : 0); axis.y = (held.down ? 1 : 0) - (held.up ? 1 : 0); }
export function clear() { queue = []; for (const a of A) pressed[a] = false; }
// ---- names for the prompts ----
const NM = { Space: ['Space', 'Espace'], ShiftLeft: ['Shift', 'Maj'], ControlLeft: ['Ctrl', 'Ctrl'], AltLeft: ['Alt', 'Alt'], CapsLock: ['Caps', 'Verr.'], ArrowLeft: ['←', '←'], ArrowRight: ['→', '→'], ArrowUp: ['↑', '↑'], ArrowDown: ['↓', '↓'], Tab: ['Tab', 'Tab'], Mouse0: ['Left click', 'Clic gauche'], Mouse1: ['Middle click', 'Clic milieu'], Mouse2: ['Right click', 'Clic droit'], Delete: ['Del', 'Suppr'], KeyM: ['M', 'M'] }, AZ = { KeyQ: 'A', KeyA: 'Q', KeyW: 'Z', KeyZ: 'W', Semicolon: 'M', Comma: ';' };
export const codeName = (c, fr) => { if (!c) return '–'; const n = NM[c]; if (n) return n[fr ? 1 : 0]; const l = layout?.get(c); if (l) return l.toUpperCase(); if (opt.azerty && AZ[c]) return AZ[c]; return c.replace(/^Key|^Digit/, '').replace(/^Numpad/, 'Num ').replace(/^Mouse/, 'Mouse '); };
const PS = ['✕', '○', '□', '△', 'L1', 'R1', 'L2', 'R2', 'Share', 'Options', 'L3', 'R3', '↑', '↓', '←', '→', 'PS', 'Pad'], XB = ['A', 'B', 'X', 'Y', 'LB', 'RB', 'LT', 'RT', 'View', 'Menu', 'LS', 'RS', '↑', '↓', '←', '→', 'Home', 'Share'], NS = ['B', 'A', 'Y', 'X', 'L', 'R', 'ZL', 'ZR', '−', '+', 'LS', 'RS', '↑', '↓', '←', '→', 'Home', '◉'];
export const padName = i => { if (!(i >= 0)) return '–'; const k = O.pad === 'auto' ? /xbox|xinput|045e/i.test(padId) ? 'xb' : /nintendo|pro controller|057e|joy-con/i.test(padId) ? 'ns' : 'ps' : O.pad; return ({ ps: PS, xb: XB, ns: NS }[k])[i] || 'B' + i; };
