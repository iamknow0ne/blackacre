// Unified input: keyboard, gamepad, touch. Every action exposes held + pressed (buffered by the caller)
export const A = ['left', 'right', 'up', 'down', 'jump', 'melee', 'shoot', 'dash', 'hook', 'heal', 'swap', 'blade', 'map', 'pause', 'ok', 'back', 'lock'];
export const held = {}, pressed = {}, released = {}; const src = { k: {}, g: {}, t: {} }; export let device = 'k'; export const axis = { x: 0, y: 0 }; export const touch = { on: false, stick: null, btn: {} };
const KEYS = { ArrowLeft: 'left', ArrowRight: 'right', ArrowUp: 'up', ArrowDown: 'down', KeyA: 'left', KeyD: 'right', KeyW: 'up', KeyS: 'down', Space: 'jump', KeyJ: 'melee', KeyK: 'shoot', KeyL: 'dash', KeyI: 'hook', KeyU: 'swap', KeyO: 'lock', KeyZ: 'jump', KeyX: 'melee', KeyC: 'shoot', ShiftLeft: 'dash', ShiftRight: 'dash', KeyV: 'hook', KeyF: 'hook', KeyQ: 'swap', KeyE: 'swap', KeyR: 'heal', KeyG: 'blade', KeyT: 'blade', KeyM: 'map', Tab: 'map', Escape: 'pause', Enter: 'ok', Backspace: 'back' };
 export const opt = { azerty: false }; export let rumbleOn = true;
let queue = []; const down = (s, a) => { if (!src[s][a]) queue.push(a); src[s][a] = 1; }, up = (s, a) => { src[s][a] = 0; };
export function init(el) {
  const map = e => /^m$/i.test(e.key) ? 'map' : e.code === 'KeyM' ? null : KEYS[e.code]; // codes are physical, so WASD is already ZQSD on AZERTY
  addEventListener('keydown', e => { const a = map(e); if (!a) return; e.preventDefault(); device = 'k'; if (!e.repeat) down('k', a); }); addEventListener('keyup', e => { const a = map(e); if (a) up('k', a); }); addEventListener('blur', () => { src.k = {}; src.t = {}; });
  if (navigator.keyboard?.getLayoutMap) navigator.keyboard.getLayoutMap().then(m => { opt.azerty = m.get('KeyQ') === 'a'; }).catch(() => {}); else opt.azerty = /^fr\b/.test(navigator.language) && !/CA|CH/.test(navigator.language);
}
let gpPrev = {}, gp = null;
export function rumble(s, w, ms) { if (device === 'g' && gp?.vibrationActuator) gp.vibrationActuator.playEffect?.('dual-rumble', { duration: ms, strongMagnitude: s, weakMagnitude: w }).catch(() => {}); else if (device === 't' && navigator.vibrate && s > .35) navigator.vibrate(Math.min(40, ms / 3)); }
function pads() {
  gp = [...(navigator.getGamepads?.() || [])].find(p => p && p.connected && p.buttons.length > 9); if (!gp) return; const b = i => gp.buttons[i]?.pressed || (gp.buttons[i]?.value > .4), x = gp.axes[0] || 0, y = gp.axes[1] || 0;
  const n = { jump: b(0), dash: b(1) || b(4), melee: b(2), heal: b(3), hook: b(5), lock: b(6), shoot: b(7), map: b(8), pause: b(9), up: b(12) || y < -.5, down: b(13) || y > .5, left: b(14) || x < -.35, right: b(15) || x > .35, swap: b(11), blade: b(10), ok: b(0), back: b(1) };
  // swap on L1 when dash is on circle: keep both
  for (const k in n) { if (n[k] && !gpPrev[k]) { device = 'g'; down('g', k); } else if (!n[k] && gpPrev[k]) up('g', k); } gpPrev = n;
}
export function tset(a, v) { device = 't'; v ? down('t', a) : up('t', a); }
export function poll() { pads(); for (const a of A) { const h = !!(src.k[a] || src.g[a] || src.t[a]); released[a] = held[a] && !h; pressed[a] = false; held[a] = h; } for (const a of queue) pressed[a] = true; queue = []; axis.x = (held.right ? 1 : 0) - (held.left ? 1 : 0); axis.y = (held.down ? 1 : 0) - (held.up ? 1 : 0); }
export function clear() { queue = []; for (const a of A) pressed[a] = false; }
