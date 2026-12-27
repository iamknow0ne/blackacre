// Everything the player can set, plus the debug cheats. Plain data; the settings screen (menu.js) edits it and main.js applies it
export const store = { get(k) { try { return JSON.parse(localStorage.getItem(k)); } catch (e) { return null; } }, set(k, v) { try { localStorage.setItem(k, JSON.stringify(v)); } catch (e) { } }, del(k) { try { localStorage.removeItem(k); } catch (e) { } } };
const coarse = globalThis.matchMedia?.('(pointer:coarse)').matches;
// graphics presets: a preset is just a set of values, so changing one of them afterwards turns the label into "Custom"
export const PRE = [
  { bloom: 0, water: 0, heat: 0, shadow: 0, contact: 0, fog: 0, fg: 1, parts: 0, res: .5 },
  { bloom: .75, water: 1, heat: 0, shadow: 0, contact: 1, fog: 1, fg: 1, parts: 1, res: .75 },
  { bloom: 1, water: 1, heat: 1, shadow: 1, contact: 1, fog: 1, fg: 1, parts: 1, res: 1 },
  { bloom: 1.25, water: 1, heat: 1, shadow: 1, contact: 1, fog: 1, fg: 1, parts: 2, res: 1 }];
export const preset = () => PRE.findIndex(p => Object.keys(p).every(k => p[k] === O[k]));
export const KB = { left: ['ArrowLeft', 'KeyA'], right: ['ArrowRight', 'KeyD'], up: ['ArrowUp', 'KeyW'], down: ['ArrowDown', 'KeyS'], jump: ['Space', 'KeyZ'], melee: ['KeyX', 'KeyJ'], shoot: ['KeyC', 'KeyK'], dash: ['ShiftLeft', 'KeyL'], hook: ['KeyV', 'KeyF', 'KeyI'], swap: ['KeyE', 'KeyQ', 'KeyU'], blade: ['KeyG', 'KeyT'], heal: ['KeyR'], lock: ['KeyO'], map: ['KeyM', 'Tab'] };
export const GB = { jump: [0], dash: [1, 4], melee: [2], shoot: [7], hook: [5], heal: [3], lock: [6], swap: [11], blade: [10], map: [8] };
export const DEF = { v: 2, lang: /^fr/.test(globalThis.navigator?.language || '') ? 'fr' : 'en',
  ...PRE[2], gore: 1, shake: 1, flash: 1, bri: 1, con: 1, sat: 1, grain: 1, vig: 1, crt: 0, fps: 60, showfps: 0,
  mast: 1, m: .8, s: .9, amb: 1,
  diff: 1, scars: 1, stopk: 1, nums: 1, hud: 1, hudo: 1, tips: 1, clock: 0,
  vib: 1, dead: .35, pad: 'auto', ts: 1, ta: 1, tl: 0, tp: {}, kb: {}, gb: {} };
const old = store.get('blackacre_opt') || {}; if (!old.v) { if (old.easy) old.diff = 0; delete old.easy; }
export const O = Object.assign({}, DEF, old, { v: 2 });
export const kb = a => O.kb[a] || KB[a] || [], gb = a => O.gb[a] || GB[a] || [];
const GROUP = { gfx: ['bloom', 'water', 'heat', 'shadow', 'contact', 'fog', 'fg', 'parts', 'res', 'gore', 'shake', 'flash', 'bri', 'con', 'sat', 'grain', 'vig', 'crt', 'fps', 'showfps'], snd: ['mast', 'm', 's', 'amb'], game: ['diff', 'scars', 'stopk', 'nums', 'hud', 'hudo', 'tips', 'clock'], ctl: ['vib', 'dead', 'pad', 'ts', 'ta', 'tl', 'tp', 'kb', 'gb'] };
export const reset = g => { for (const k of GROUP[g]) O[k] = typeof DEF[k] === 'object' ? {} : DEF[k]; };
// ---- cheats: none of the switches touch the save, so turning them off puts everything back ----
export const Ch = Object.assign({ god: 0, inv: 0, one: 0, ammo: 0, flask: 0, arms: 0, skills: 0, charms: 0, dmg: 1, fly: 0, air: 0, dash: 0, speed: 1, freeze: 0, boxes: 0, stats: 0 }, store.get('blackacre_cheat') || {});
export const cheating = () => !!(Ch.god || Ch.inv || Ch.one || Ch.ammo || Ch.flask || Ch.arms || Ch.skills || Ch.charms || Ch.dmg !== 1 || Ch.fly || Ch.air || Ch.dash || Ch.speed !== 1 || Ch.freeze);
export const cheatsOff = () => { for (const k in Ch) Ch[k] = k === 'dmg' || k === 'speed' ? 1 : 0; };
export const saveCheats = () => store.set('blackacre_cheat', Ch);
export const ALLAB = { dash: 1, shotgun: 1, hook: 1, spurs: 1, crowstep: 1, rotgun: 1, bell: 1 };
