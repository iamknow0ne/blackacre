// World data. All rooms sit on one shared tile grid (wx,wy); openings on touching edges connect by themselves.
export const T = { AIR: 0, SOLID: 1, PLAT: 2, SPIKE: 3, CRACK: 4, ROOT: 5 };
export const rooms = {}; const list = [];
class B {
  constructor(id, z, wx, wy, w, h, o) { Object.assign(this, { id, z, wx, wy, w, h, ...o }); this.t = new Uint8Array(w * h); this.props = []; this.lights = []; this.ents = []; this.walls = []; this.opens = []; this.beams = []; this.dec = []; }
  set(x, y, w, h, v) { for (let j = y; j < y + h; j++) for (let i = x; i < x + w; i++) if (i >= 0 && j >= 0 && i < this.w && j < this.h) this.t[j * this.w + i] = v; return this; }
  solid(x, y, w, h) { return this.set(x, y, w, h, 1); } air(x, y, w, h) { return this.set(x, y, w, h, 0); }
  floor(y, x = 0, w = this.w) { return this.solid(x, y, w, this.h - y); }
  box() { return this.solid(0, 0, this.w, 1).solid(0, 0, 1, this.h).solid(this.w - 1, 0, 1, this.h); }
  shell(t = 2, s = 2) { return this.solid(0, 0, this.w, t).solid(0, 0, s, this.h).solid(this.w - s, 0, s, this.h); }
  exitL(y, h = 4, d = 3) { return this.air(0, y, d, h); } exitR(y, h = 4, d = 3) { return this.air(this.w - d, y, d, h); }
  plat(x, y, w) { return this.set(x, y, w, 1, 2); } spike(x, y, w) { return this.set(x, y, w, 1, 3); } crack(x, y, w, h) { return this.set(x, y, w, h, 4); } root(x, y, w, h) { return this.set(x, y, w, h, 5); }
  p(n, x, y, o = {}) { this.props.push({ n, x, y, ...o }); return this; }
  l(x, y, c, r = 130, o = {}) { this.lights.push({ x, y, c, r, ...o }); return this; }
  e(k, x, y, o = {}) { this.ents.push({ k, x, y, ...o }); return this; }
  wall(x, y, w, h, n, o = {}) { this.walls.push({ x, y, w, h, n, ...o }); return this; }
  beam(x, y, w, h, c, a = .3, sl = .25) { this.beams.push({ x, y, w, h, c, a, sl }); return this; }
}
const room = (id, z, wx, wy, w, h, o, f) => { const b = new B(id, z, wx, wy, w, h, o); f(b); rooms[id] = b; list.push(b); };
const TEAL = '#3fe0c0', RED = '#ff3028', SOD = '#ff9a40', MAG = '#ff38c0', BLU = '#5a7cff', WHT = '#dfe8ff', FIRE = '#ff7a22', GRN = '#54ff5e', GOLD = '#ffd070', FOG = '#aab4b8', MOON = '#8fb4ff', AMB = '#ffb45a', AQUA = '#4fc4ff', VIO = '#9a5cff';
// ============================ THE GUTTERS ============================
room('g1', 'gut', 0, 0, 74, 17, { name: 'n_g1' }, b => {
  b.floor(14); b.solid(0, 0, 3, 14); b.air(34, 14, 4, 2); b.spike(34, 15, 4); b.solid(20, 12, 5, 2); b.solid(50, 11, 9, 3).plat(46, 12, 4);
  b.solid(71, 0, 3, 10);
  b.wall(0, 3, 13, 11, 1).wall(41, 4, 20, 10, 2).wall(64, 0, 10, 14, 1);
  b.p('gut_vent', 22, 12).p('gut_vent', 54, 11).p('gut_lamp', 15.5, 14).p('gut_antenna', 30, 14).p('gut_crates', 43, 14).p('gut_neon1', 55, 7, { wall: 1 }).p('gut_lamp', 62, 14).p('gut_barrel', 65.4, 14).p('gut_watertower', 28, 14, { back: 1 });
  b.l(55, 7, MAG, 120, { flick: .1 }).l(70, 6, RED, 150);
  b.e('start', 7, 14).e('phone', 11, 14, { n: 0 }).e('tip', 17, 14, { t: 'tip_move' }).e('tip', 27, 14, { t: 'tip_jump' }).e('thug', 44, 14).e('tip', 40, 14, { t: 'tip_melee' }).e('thug', 54, 11).e('tip', 50, 11, { t: 'tip_shoot' }).e('gunner', 67, 14).e('crate', 48, 14).e('barrel', 58, 11);
});
room('g2', 'gut', 74, 0, 30, 53, { name: 'n_g2' }, b => {
  b.shell(0, 2); b.solid(0, 14, 9, 2).exitL(10); b.floor(50);
  b.plat(12, 17, 7).plat(21, 20, 7).solid(24, 13, 6, 2); b.plat(10, 24, 8).solid(0, 33, 10, 3).plat(13, 29, 6).plat(21, 26, 7); b.plat(12, 34, 6).plat(20, 38, 8).plat(11, 42, 7).solid(2, 44, 5, 1).plat(20, 46, 8);
  b.exitL(31, 2, 4).exitL(46).exitR(46); b.solid(2, 28, 5, 3);
  b.wall(0, 0, 30, 50, 2); b.p('gut_neon2', 15, 8, { wall: 1 }).p('gut_fireescape', 23.5, 26, { wall: 1 }).p('gut_fireescape', 15, 41, { wall: 1 }).p('gut_dumpster', 12, 50).p('gut_van', 20, 50, { back: 1 }).p('gut_halogen', 5, 38, { wall: 1 }).p('gut_window', 24, 31, { wall: 1 }).p('gut_window', 6, 21, { wall: 1 });
  b.l(15, 8, TEAL, 170).l(5, 38.5, SOD, 150, { flick: .15 }).l(24, 31, GRN, 90).l(15, 46, RED, 150).l(6, 21, TEAL, 100);
  b.e('gunner', 25, 20).e('thug', 14, 24).e('hound', 14, 50).e('thug', 22, 50).e('coin', 27, 12, { v: 25 }).e('crate', 8, 50).e('tip', 6, 33, { t: 'tip_low' }).e('barrel', 25, 50);
});
room('g3', 'gut', 104, 36, 84, 17, { name: 'n_g3' }, b => {
  b.floor(14); b.solid(20, 11, 13, 3).plat(16, 12, 4); b.solid(54, 12, 6, 2).solid(56, 10, 4, 2).plat(63, 9, 7); b.solid(0, 0, 2, 10).solid(82, 0, 2, 10);
  b.wall(0, 0, 20, 14, 1).wall(20, 2, 14, 12, 3).wall(52, 0, 32, 14, 2);
  b.p('gut_policecar', 10, 14, { back: 1 }).p('gut_van', 40, 14, { back: 1 }).p('gut_fence', 47, 14, { back: 1 }).p('gut_fence', 36, 14, { back: 1 }).p('gut_lamp', 36, 14).p('gut_neon1', 27, 6, { wall: 1 }).p('gut_door', 76, 14, { wall: 1 }).p('gut_barrel', 51, 14).p('gut_tires', 49, 14).p('gut_dumpster', 73, 14).p('gut_window', 60, 5, { wall: 1 }).p('gut_window', 70, 5, { wall: 1 }).p('gut_crates', 30, 11);
  b.l(8, 9, BLU, 150, { strobe: 1 }).l(27, 6, MAG, 150).l(60, 5, TEAL, 120).l(76, 9, RED, 170);
  b.beam(36, 3, 5, 11, TEAL, .18);
  b.e('hound', 25, 11).e('thug', 30, 11).e('gunner', 45, 14).e('thug', 42, 14).e('hound', 50, 14).e('gunner', 66, 9).e('thug', 70, 14).e('thug', 76, 14).e('crate', 34, 14).e('crate', 35, 14).e('barrel', 47, 14).e('barrel', 72, 14).e('coin', 58, 9, { v: 15 });
});
room('g4', 'gut', 188, 19, 34, 34, { name: 'n_g4', safe: 0 }, b => {
  b.shell(0, 2).floor(31); b.exitL(27); b.plat(9, 28, 6).plat(17, 25, 6).solid(24, 22, 10, 2).plat(15, 20, 6).plat(7, 17, 6).solid(18, 14, 16, 2).plat(13, 15, 5); b.solid(30, 0, 4, 10); b.exitR(10, 4, 4); b.solid(26, 24, 8, 5); b.exitR(29, 2, 8); b.solid(20, 27, 0, 0);
  b.wall(0, 0, 34, 31, 3); b.p('gut_neon2', 24, 8, { wall: 1 }).p('gut_lamp', 5, 31).p('gut_window', 10, 11, { wall: 1 }).p('gut_brazier', 14, 31).p('gut_fireescape', 11, 28, { wall: 1 }).p('gut_dumpster', 20.5, 31).p('gut_ropes', 27, 14);
  b.l(24, 8, MAG, 190).l(10, 11, TEAL, 100).l(28, 27, RED, 60);
  b.e('phone', 8, 31, { n: 1 }).e('penny', 17, 31).e('gunner', 21, 25).e('hound', 28, 22).e('thug', 22, 14).e('coin', 30, 21, { v: 20 }).e('tip', 24, 31, { t: 'tip_low' });
  b.e('charm', 10, 17, { a: 'rosary' });
});
room('g5', 'gut', 222, 19, 42, 17, { name: 'n_g5', boss: 'dolly' }, b => {
  b.shell(1, 2).floor(14); b.exitL(10); b.plat(8, 9, 6).plat(28, 9, 6);
  b.wall(0, 0, 42, 14, 1); b.p('gut_neon1', 21, 4, { wall: 1 }).p('gut_lampred', 6, 5, { wall: 1 }).p('gut_lampred', 36, 5, { wall: 1 }).p('gut_crowd', 14, 14, { back: 1 }).p('gut_crowd', 29, 14, { back: 1 }).p('gut_ropes', 21, 14, { back: 1 });
  b.l(21, 4, MAG, 260, { i: 1.4 }).l(8, 8, RED, 200).l(34, 8, RED, 200).l(21, 11, '#ffb0d0', 210, { i: .55 }); b.beam(17, 0, 8, 14, MAG, .16, 0);
  b.e('boss', 28, 14, { b: 'dolly' }).e('relic', 34, 14, { a: 'dash', boss: 'dolly' });
  b.e('arm', 25, 14, { a: 'h', boss: 'dolly' });
});
room('g6', 'gut', 40, 19, 34, 17, { name: 'n_g6' }, b => {
  b.shell(2, 2).floor(14); b.exitR(12, 2, 8); b.solid(26, 2, 6, 10); b.plat(8, 11, 6).plat(3, 8, 5).plat(12, 7, 6);
  b.wall(0, 0, 34, 14, 3); b.p('gut_window', 17, 6, { wall: 1 }).p('gut_brazier', 20, 14).p('gut_crates', 12, 14); b.l(17, 6, GRN, 120).l(6, 5, GOLD, 90);
  b.e('heart', 5, 8, { n: 0 }).e('hound', 14, 14).e('hound', 18, 14).e('crate', 10, 14).e('crate', 11, 14);
  b.e('arm', 15, 7, { a: 'd' });
});
room('g7', 'gut', 30, 36, 44, 17, { name: 'n_g7' }, b => {
  b.shell(1, 2).exitL(10).exitR(10); b.floor(14, 0, 8).floor(14, 35, 9); b.solid(8, 16, 27, 1).spike(8, 15, 27); b.root(3, 14, 4, 3); b.solid(21, 15, 2, 1);
  b.wall(0, 0, 44, 16, 2); b.p('gut_lamp', 38, 14).p('gut_window', 13, 5, { wall: 1 }).p('gut_window', 27, 5, { wall: 1 }).p('gut_halogen', 21, 3, { wall: 1 }); b.l(21, 4, SOD, 190).l(13, 5, TEAL, 90).l(27, 5, TEAL, 90).l(3, 8, FOG, 120);
  b.e('ring', 28, 6).e('ring', 21, 6).e('ring', 13, 6).e('tip', 36, 14, { t: 'tip_chasm' }).e('coin', 21, 4, { v: 30 });
});
// ============================ TUSK & SONS ============================
room('s1', 'sla', 222, 36, 72, 17, { name: 'n_s1' }, b => {
  b.shell(2, 2).floor(14); b.solid(0, 2, 6, 10); b.exitL(12, 2, 6).exitR(10); b.solid(22, 12, 8, 2).plat(34, 11, 6).solid(44, 10, 12, 4).plat(41, 12, 3);
  b.wall(0, 0, 72, 14, 1); b.p('sla_hanglamp', 13, 2, { ceil: 1 }).p('sla_carcass', 18, 2, { ceil: 1 }).p('sla_carcass2', 26, 2, { ceil: 1 }).p('sla_vat', 37, 14, { back: 1 }).p('sla_hooks', 32, 2, { ceil: 1 }).p('sla_grinder', 49, 10, { back: 1 }).p('sla_hanglamp', 49, 2, { ceil: 1 }).p('sla_carcass', 60, 2, { ceil: 1 }).p('sla_bin', 65, 14).p('sla_sign', 10, 8, { wall: 1 });
  b.l(13, 4, WHT, 160).l(49, 4, WHT, 150, { flick: .3 }).l(35, 8, SOD, 160).l(68, 8, RED, 120); b.beam(20, 2, 6, 12, SOD, .2, .3).beam(56, 2, 7, 12, SOD, .22, .3);
  b.e('phone', 11, 14, { n: 2 }).e('butcher', 26, 12).e('thug', 38, 14).e('hog', 60, 14).e('butcher', 52, 10).e('crate', 43, 14).e('barrel', 58, 14).e('coin', 37, 10, { v: 15 });
  b.e('arm', 47, 10, { a: 'n' });
});
room('s2', 'sla', 294, 19, 34, 51, { name: 'n_s2' }, b => {
  b.shell(2, 2).floor(48); b.exitL(27).exitR(10).exitR(44); b.solid(0, 31, 14, 2); b.plat(16, 28, 6).plat(24, 25, 7).plat(15, 22, 6).plat(5, 19, 7).plat(14, 16, 6).solid(22, 14, 12, 2);
  b.plat(17, 35, 6).plat(25, 38, 6).plat(16, 41, 6).plat(6, 44, 6); b.solid(2, 37, 4, 2); b.spike(14, 47, 0);
  b.wall(0, 0, 34, 48, 2); b.p('sla_hooks', 10, 2, { ceil: 1 }).p('sla_carcass', 20, 2, { ceil: 1 }).p('sla_hanglamp', 28, 2, { ceil: 1 }).p('sla_pipe', 6, 28, { wall: 1 }).p('sla_vat', 12, 48, { back: 1 }).p('sla_fan', 17, 10, { wall: 1 }).p('sla_fan', 9, 38, { wall: 1 }).p('sla_bin', 26, 48);
  b.l(28, 4, WHT, 170).l(17, 10, SOD, 150).l(9, 38, SOD, 150).l(28, 43, RED, 160).l(6, 26, WHT, 110, { flick: .2 }); b.beam(6, 6, 8, 25, SOD, .16, .2);
  b.e('butcher', 26, 14).e('thug', 27, 25).e('gunner', 8, 19).e('hog', 20, 48).e('coin', 4, 36, { v: 25 }).e('barrel', 10, 31).e('gunner', 27, 38);
  b.e('charm', 7, 19, { a: 'twine' });
});
room('s3', 'sla', 328, 19, 36, 17, { name: 'n_s3' }, b => {
  b.shell(2, 2).floor(14).exitL(10).exitR(10, 4, 5).crack(32, 10, 3, 4); b.solid(14, 12, 8, 2);
  b.wall(0, 0, 36, 14, 3); b.p('sla_hanglamp', 18, 2, { ceil: 1 }).p('sla_carcass2', 10, 2, { ceil: 1 }).p('sla_carcass', 26, 2, { ceil: 1 }).p('sla_saw', 8, 14, { back: 1 }).p('sla_bin', 28, 14); b.l(18, 4, WHT, 200).l(33, 11, GOLD, 60); b.beam(12, 2, 12, 10, WHT, .15, 0);
  b.e('relic', 18, 12, { a: 'shotgun' }).e('ambush', 18, 12, { need: 'shotgun', ks: ['hog', 'butcher', 'thug'], at: [[6, 14], [29, 14], [26, 14]] });
});
room('s4', 'sla', 328, 53, 78, 17, { name: 'n_s4' }, b => {
  b.shell(2, 2).floor(14).exitL(10).exitR(10); b.solid(26, 10, 4, 4).crack(26, 10, 4, 4).solid(26, 2, 4, 8); b.solid(36, 12, 14, 2).plat(38, 8, 10); b.air(54, 14, 6, 2).spike(54, 15, 6); b.solid(16, 12, 5, 2);
  b.wall(0, 0, 78, 14, 1); b.p('sla_hooks', 10, 2, { ceil: 1 }).p('sla_conveyor', 42, 12, { back: 1 }).p('sla_hanglamp', 20, 2, { ceil: 1 }).p('sla_hanglamp', 43, 2, { ceil: 1 }).p('sla_carcass', 34, 2, { ceil: 1 }).p('sla_carcass2', 51, 2, { ceil: 1 }).p('sla_carcass', 62, 2, { ceil: 1 }).p('sla_vat', 65, 14, { back: 1 }).p('sla_door', 74, 14, { wall: 1 }).p('sla_saw', 8, 14, { back: 1 });
  b.l(20, 4, WHT, 150).l(43, 4, WHT, 170, { flick: .15 }).l(57, 9, RED, 150).l(70, 6, SOD, 160); b.beam(8, 2, 7, 12, SOD, .2, .3).beam(60, 2, 7, 12, SOD, .2, .3);
  b.e('thug', 12, 14).e('butcher', 19, 12).e('tip', 22, 14, { t: 'tip_crack' }).e('hog', 46, 12).e('gunner', 43, 8).e('butcher', 48, 12).e('phone', 70, 14, { n: 3 }).e('crate', 33, 14).e('crate', 34, 14).e('crate', 34, 13).e('coin', 43, 7, { v: 25 });
});
room('s5', 'sla', 406, 53, 44, 17, { name: 'n_s5', boss: 'sowking' }, b => {
  b.shell(2, 2).floor(14).exitL(10).exitR(10); b.plat(7, 9, 5).plat(32, 9, 5);
  b.wall(0, 0, 44, 14, 2); b.p('sla_hanglamp', 12, 2, { ceil: 1 }).p('sla_hanglamp', 32, 2, { ceil: 1 }).p('sla_carcass', 6, 2, { ceil: 1 }).p('sla_carcass2', 22, 2, { ceil: 1 }).p('sla_carcass', 38, 2, { ceil: 1 }).p('sla_grinder', 22, 14, { back: 1 }).p('sla_saw', 12, 14, { back: 1 }).p('sla_saw', 33, 14, { back: 1 });
  b.l(12, 4, WHT, 170).l(32, 4, WHT, 170).l(22, 9, RED, 220, { i: 1.1 }); b.beam(18, 2, 9, 12, SOD, .24, 0);
  b.e('boss', 30, 14, { b: 'sowking' }).e('relic', 36, 14, { a: 'hook', boss: 'sowking' });
  b.e('arm', 27, 14, { a: 'c', boss: 'sowking' });
});
room('s6', 'sla', 364, 19, 86, 17, { name: 'n_s6' }, b => {
  b.shell(2, 2).floor(14).exitL(10).exitR(10); b.solid(14, 11, 6, 3).solid(26, 9, 6, 5); b.air(36, 14, 14, 2).spike(36, 15, 14); b.solid(56, 11, 10, 3).solid(70, 12, 4, 2); b.plat(59, 7, 6);
  b.wall(0, 0, 86, 14, 3); for (const x of [8, 22, 33, 53, 68, 78]) b.p(x % 2 ? 'sla_carcass' : 'sla_carcass2', x, 2, { ceil: 1 }); b.p('sla_hanglamp', 17, 2, { ceil: 1 }).p('sla_hanglamp', 43, 2, { ceil: 1 }).p('sla_hanglamp', 61, 2, { ceil: 1 });
  b.l(17, 4, '#9fd8ff', 160).l(43, 4, '#9fd8ff', 190).l(61, 4, '#9fd8ff', 160).l(80, 7, SOD, 130); b.beam(38, 2, 10, 12, '#9fd8ff', .16, 0);
  b.e('ring', 40, 6).e('ring', 46, 6).e('butcher', 61, 11).e('hog', 75, 14).e('hog', 23, 14).e('gunner', 29, 9).e('heart', 62, 7, { n: 1 }).e('ammo', 17, 11, { n: 0 });
});
room('s7', 'sla', 450, 19, 30, 51, { name: 'n_s7' }, b => {
  b.shell(2, 2).floor(48).exitL(44).exitL(10); b.solid(0, 14, 9, 2); b.solid(20, 41, 8, 2); b.solid(2, 34, 6, 2).solid(20, 27, 8, 2).solid(2, 21, 7, 2);
  b.wall(0, 0, 30, 48, 2); b.p('sla_fan', 15, 12, { wall: 1 }).p('sla_fan', 15, 32, { wall: 1 }).p('sla_hooks', 14, 2, { ceil: 1 }).p('sla_pipe', 24, 38, { wall: 1 }).p('sla_bin', 24, 48); b.l(15, 12, SOD, 180).l(15, 32, SOD, 180).l(8, 44, RED, 140).l(5, 8, WHT, 130); b.beam(10, 0, 9, 44, SOD, .15, 0);
  b.e('ring', 14, 42).e('ring', 17, 36).e('ring', 13, 29).e('ring', 14, 22).e('ring', 15, 16).e('ring', 12, 11).e('tip', 8, 48, { t: 'tip_hook' }).e('gunner', 5, 34).e('butcher', 24, 27).e('thug', 5, 21).e('coin', 25, 40, { v: 30 });
  b.e('arm', 23, 41, { a: 'f' });
  b.e('charm', 3, 34, { a: 'horn' });
});
// ============================ BLACK ACRE ============================
room('c1', 'corn', -60, 36, 90, 17, { name: 'n_c1' }, b => {
  b.floor(14); b.solid(88, 0, 2, 10); b.solid(28, 12, 10, 2).solid(54, 11, 8, 3).solid(62, 12, 6, 2).air(44, 14, 5, 2).spike(44, 15, 5); b.solid(0, 0, 2, 10);
  b.p('corn_cross', 80, 14).p('corn_cross', 33, 12).p('corn_scarepost', 58, 11, { back: 1 }).p('corn_fence', 75, 14, { back: 1 }).p('corn_fence', 20, 14, { back: 1 }).p('corn_hay', 65, 12).p('corn_tractor', 14, 14, { back: 1 }).p('corn_lantern', 85, 14).p('corn_deadtree', 40, 14, { back: 1 }).p('corn_row', 24, 14, { back: 1, rep: 3 }).p('corn_row', 68, 14, { back: 1, rep: 3 }).p('corn_row', 4, 14, { back: 1, rep: 2 }).p('corn_row', 50, 14, { back: 1, rep: 2 }).p('corn_scarepost', 6, 14, { back: 1 });
  b.l(85, 11, GOLD, 130, { flick: .2 }).l(58, 5, FOG, 200, { sh: 0 }).l(20, 5, FOG, 220, { sh: 0 }).l(36, 4, FOG, 180, { sh: 0 });
  b.e('phone', 82, 14, { n: 4 }).e('scarecrow', 70, 14).e('crow', 58, 6).e('scarecrow', 51, 14).e('scarecrow', 41, 14).e('crow', 34, 5).e('crow', 30, 7).e('scarecrow', 22, 14).e('scarecrow', 12, 14).e('coin', 59, 10, { v: 25 }).e('hound', 8, 14).e('crate', 72, 14);
});
room('c2', 'corn', -100, 2, 40, 51, { name: 'n_c2' }, b => {
  b.solid(0, 0, 2, 51).solid(38, 0, 2, 51).floor(48); b.exitR(44).exitL(44).exitL(10).exitR(10); b.solid(2, 14, 6, 2).solid(32, 14, 6, 2); // top ledges
  b.solid(14, 16, 3, 27).solid(23, 20, 3, 25).solid(26, 36, 4, 2).solid(9, 30, 5, 2); b.plat(17, 41, 6).solid(17, 30, 2, 2).solid(21, 24, 2, 2).plat(17, 18, 6).solid(8, 22, 6, 2).plat(26, 20, 7).plat(29, 17, 4);
  b.wall(0, 0, 40, 48, 0); b.p('corn_bigtree', 19.5, 48, { back: 1 }).p('corn_cross', 6, 48).p('corn_row', 10, 48, { back: 1, rep: 2 }).p('corn_row', 28, 48, { back: 1, rep: 2 }).p('corn_lantern', 35, 48).p('corn_lantern', 5, 14).p('corn_scarepost', 34, 14, { back: 1 });
  b.l(35, 45, GOLD, 130).l(20, 34, FOG, 220, { sh: 0 }).l(20, 12, FOG, 240, { sh: 0 }).l(5, 11, GOLD, 120);
  b.e('well', 18, 48, { w: 4 }).e('scarecrow', 30, 48).e('scarecrow', 10, 48).e('crow', 12, 34).e('crow', 28, 26).e('crow', 20, 14).e('tip', 21, 48, { t: 'tip_climb' }).e('coin', 28, 35, { v: 30 }).e('coin', 11, 29, { v: 20 }).e('phone', 5, 14, { n: 5 });
});
room('c3', 'corn', -150, 36, 50, 17, { name: 'n_c3' }, b => {
  b.shell(1, 2).floor(14).exitR(10); b.solid(20, 11, 10, 3).plat(8, 9, 8).plat(33, 9, 7); b.solid(2, 12, 4, 2);
  b.wall(0, 0, 50, 14, 1); b.p('corn_barndoor', 44, 14, { wall: 1 }).p('corn_hay', 14, 14).p('corn_hay', 36, 14).p('corn_lantern', 23, 11).p('corn_hay', 38, 14, { back: 1 }).p('corn_skulls', 25, 5, { wall: 1 }).p('corn_tractor', 12, 14, { back: 1 }); b.l(23, 8, GOLD, 170, { flick: .2 }).l(44, 8, FOG, 150).l(8, 5, SOD, 130); b.beam(28, 0, 6, 14, FOG, .25, .3).beam(6, 0, 5, 14, FOG, .2, .3);
  b.crack(0, 8, 2, 4);
  b.e('relic', 25, 11, { a: 'spurs' }).e('ambush', 25, 11, { need: 'spurs', ks: ['scarecrow', 'scarecrow', 'butcher', 'crow'], at: [[16, 14], [34, 14], [10, 14], [25, 4]] }).e('ammo', 11, 8, { n: 1 });
  b.e('charm', 36, 9, { a: 'veil' }).e('tip', 4, 12, { t: 'tip_crack' });
});
room('c4', 'corn', -146, 2, 46, 17, { name: 'n_c4', boss: 'oldnail' }, b => {
  b.floor(14).solid(0, 0, 2, 17).exitR(10); b.solid(44, 0, 2, 10); b.plat(8, 9, 6).plat(31, 9, 6);
  b.p('corn_cross', 5, 14, { back: 1 }).p('corn_cross', 40, 14, { back: 1 }).p('corn_deadtree', 22, 14, { back: 1 }).p('corn_row', 4, 14, { back: 1, rep: 5 }); b.l(22, 4, FOG, 260, { sh: 0, i: 1.2 }).l(8, 6, GOLD, 110).l(37, 6, GOLD, 110);
  b.e('boss', 16, 14, { b: 'oldnail' }).e('relic', 9, 14, { a: 'crowstep', boss: 'oldnail' });
  b.e('arm', 18, 14, { a: 'y', boss: 'oldnail' });
});
room('c5', 'corn', -60, 2, 36, 17, { name: 'n_c5' }, b => {
  b.floor(14).solid(34, 0, 2, 17).solid(0, 0, 2, 10); b.air(8, 14, 5, 2).spike(8, 15, 5).air(20, 14, 5, 2).spike(20, 15, 5); b.p('corn_cross', 16, 14).p('corn_cross', 28, 14).p('corn_scarepost', 31, 14, { back: 1 }).p('corn_row', 25, 14, { back: 1 }).p('corn_lantern', 29.5, 14); b.l(29.5, 11, GOLD, 130).l(12, 4, FOG, 220, { sh: 0 });
  b.e('crow', 14, 6).e('crow', 23, 5).e('scarecrow', 17, 14).e('heart', 31, 14, { n: 2 });
  b.e('arm', 27, 14, { a: 'l' });
});
// ============================ SAINT ORLA'S ============================
room('h1', 'cha', -234, 36, 84, 17, { name: 'n_h1', water: 13.25, wn: [5] }, b => {
  b.floor(14).solid(0, 0, 2, 10).solid(82, 0, 2, 17).air(82, 8, 2, 4).solid(75, 12, 7, 5).solid(71, 13, 4, 4); b.plat(45, 11, 5).plat(38, 8, 5).plat(30, 10, 5); b.solid(54, 12, 6, 2);
  b.wall(0, 0, 20, 14, 1); b.p('cha_gate', 65, 14, { back: 1 }).p('cha_lamp', 79.5, 12).p('cha_grave2', 72.5, 13).p('cha_grave1', 60.5, 14).p('cha_angel', 57, 12, { back: 1 }).p('cha_boat', 49, 14.3, { back: 1 }).p('cha_grave1', 42, 14).p('cha_grave2', 36, 14).p('cha_angel2', 31, 14, { back: 1 }).p('cha_lamp', 23, 14).p('cha_coffin', 26, 14).p('cha_lilies', 33.5, 13.9).p('cha_lilies', 52, 13.9).p('cha_saint', 13, 14).p('cha_grave1', 69, 14);
  b.l(50, 3, MOON, 300, { sh: 0, i: 1.35 }).l(30, 4, MOON, 260, { sh: 0, i: 1.2 }).l(68, 4, MOON, 260, { sh: 0, i: 1.2 });
  b.e('phone', 77, 12, { n: 8 }).e('drowned', 61, 14).e('cherub', 52, 6).e('drowned', 40, 14).e('charm', 40, 8, { a: 'dice' }).e('cherub', 30, 5).e('mourner', 20, 14).e('crate', 63, 14).e('barrel', 28, 14).e('drowned', 12, 14).e('coin', 32, 10, { v: 25 });
});
room('h2', 'cha', -294, 19, 60, 34, { name: 'n_h2', water: 30.3, wn: [1, 3, 8, 2] }, b => {
  b.shell(2, 2).floor(31).exitR(27).exitL(27).exitL(8).exitR(10); b.air(27, 31, 5, 3); b.solid(50, 14, 10, 2).solid(0, 12, 10, 2);
  b.plat(44, 27, 6).plat(36, 24, 6).plat(45, 21, 6).plat(38, 18, 5).plat(45, 16, 4).plat(27, 21, 6).plat(18, 18, 6).plat(11, 15, 5).plat(12, 27, 6).plat(20, 24, 6);
  b.wall(0, 0, 60, 31, 1); b.p('cha_chandelier', 15, 2, { ceil: 1 }).p('cha_chandelier2', 30, 2, { ceil: 1 }).p('cha_chandelier', 45, 2, { ceil: 1 }).p('cha_altar', 9, 31, { back: 1 }).p('cha_pew', 18, 31).p('cha_pew', 23, 31, { back: 1 }).p('cha_pew', 37, 31).p('cha_pew', 43, 31).p('cha_candles', 34, 31).p('cha_candles2', 14, 31).p('cha_column', 54, 31, { back: 1 }).p('cha_column', 4.5, 31, { back: 1 }).p('cha_candles', 55, 14).p('cha_candles2', 5, 12).p('cha_confession', 49, 31, { back: 1 }).p('cha_nets', 34, 18, { ceil: 1 }).p('cha_lilies', 29.5, 31);
  b.beam(6, 2, 6, 28, VIO, .20, .22).beam(22, 2, 7, 29, AQUA, .20, .22).beam(40, 2, 6, 28, MAG, .16, .22).l(20, 8, VIO, 150, { sh: 0 }).l(40, 8, AQUA, 150, { sh: 0 }).l(29.5, 33, AQUA, 110);
  b.e('mourner', 19, 31).e('mourner', 40, 31).e('cherub', 30, 12).e('cherub', 47, 8).e('drowned', 45, 31).e('tip', 25, 31, { t: 'tip_deep' }).e('coin', 29, 20, { v: 25 }).e('crate', 52, 31).e('crate', 6, 31).e('mourner', 20, 18);
});
room('h3', 'cha', -324, 2, 30, 51, { name: 'n_h3', wn: [3, 5, 2] }, b => {
  b.shell(2, 2).floor(48).exitR(44).exitR(25); b.solid(20, 29, 10, 2).solid(2, 23, 6, 2).solid(20, 17, 8, 2).solid(2, 11, 10, 2); b.plat(8, 45, 6).plat(15, 42, 6).plat(6, 39, 6).plat(13, 36, 5).plat(18, 33, 5).plat(12, 26, 6).plat(11, 20, 6).plat(11, 14, 6);
  b.wall(0, 0, 30, 48, 1); b.p('cha_bell', 16, 2, { ceil: 1 }).p('cha_bell2', 23, 2, { ceil: 1 }).p('cha_bell2', 9, 25, { ceil: 1 }).p('cha_candles', 5, 48).p('cha_candles2', 24, 17).p('cha_candles', 5, 23).p('cha_saint', 24, 29).p('cha_organ', 13, 48, { back: 1 }).p('cha_candles', 10.5, 11).p('cha_coffin', 22, 48);
  b.l(16, 8, MOON, 190).l(15, 30, VIO, 140, { sh: 0 }).beam(12, 2, 8, 44, MOON, .16, .1).l(5, 8, GOLD, 90);
  b.e('cherub', 14, 38).e('mourner', 24, 17).e('cherub', 16, 22).e('relic', 6, 11, { a: 'bell' }).e('ambush', 6, 11, { need: 'bell', ks: ['cherub', 'mourner', 'cherub'], at: [[16, 8], [10, 11], [22, 9]] }).e('coin', 25, 48, { v: 30 }).e('crate', 26, 48).e('barrel', 25, 29);
});
room('h4', 'cha', -234, 19, 40, 17, { name: 'n_h4', wn: [4, 2] }, b => {
  b.shell(1, 2).floor(14).exitL(10); b.solid(28, 12, 10, 2); b.wall(0, 0, 40, 14, 1); b.p('cha_chandelier', 12, 1, { ceil: 1 }).p('cha_chandelier2', 26, 1, { ceil: 1 }).p('cha_organ', 13, 14, { back: 1 }).p('cha_candles', 20, 14).p('cha_candles', 29, 12).p('cha_confession', 6, 14, { back: 1 }).p('cha_saint', 36, 12); b.l(33, 7, GOLD, 130);
  b.e('book', 23, 14, { t: 'book_name', fl: 'name' }).e('charm', 33, 12, { a: 'obol' }).e('mourner', 17, 14).e('mourner', 30, 12).e('heart', 36, 12, { n: 4 }).e('crate', 9, 14);
});
room('h5', 'cha', -294, 53, 60, 34, { name: 'n_h5', water: -4, am: 1.7, wn: [6, 7], wc: [.13, .38, .52] }, b => {
  b.shell(2, 2).floor(31).exitL(27); b.air(27, 0, 5, 2); b.solid(12, 9, 12, 3).solid(37, 11, 13, 3).solid(20, 19, 16, 2).solid(2, 17, 9, 2).solid(46, 21, 12, 2).solid(27, 25, 4, 6).solid(12, 27, 5, 4).solid(42, 28, 6, 3);
  b.wall(0, 0, 60, 31, 1); b.p('cha_weed2', 6, 31).p('cha_weed', 10, 31).p('cha_weed', 20, 31).p('cha_weed2', 24, 31).p('cha_weed2', 35, 31).p('cha_weed', 39, 31).p('cha_weed2', 52, 31).p('cha_weed', 15, 9).p('cha_weed', 47, 11).p('cha_weed', 5, 17).p('cha_tomb', 28, 19).p('cha_tomb', 42, 11).p('cha_coffin', 18, 9).p('cha_angel2', 33, 31, { back: 1 }).p('cha_column', 50, 31, { back: 1 }).p('cha_boat', 53, 21).p('cha_grave2', 9, 17).p('cha_nets', 30, 21, { ceil: 1 }).p('cha_column', 22, 31, { back: 1 });
  b.l(29.5, 3, MOON, 210).l(8, 28, AQUA, 170).l(28, 15, AQUA, 150).l(44, 8, GRN, 130).l(52, 18, AQUA, 150).l(37, 28, AQUA, 170).l(16, 22, VIO, 130).beam(25, 0, 8, 30, MOON, .3, 0).beam(40, 0, 5, 26, AQUA, .14, .2);
  b.e('drowned', 24, 19).e('drowned', 38, 31).e('drowned', 20, 31).e('ammo', 55, 21, { n: 3 }).e('coin', 4, 17, { v: 40 }).e('coin', 45, 11, { v: 30 }).e('drowned', 50, 21).e('tip', 29, 8, { t: 'tip_swim' });
});
room('h6', 'cha', -340, 70, 46, 17, { name: 'n_h6', water: 9.5, wn: [7, 2, 6] }, b => {
  b.shell(1, 2).floor(14).exitR(10).exitL(4); b.solid(0, 8, 13, 9).solid(13, 10, 5, 7).solid(26, 12, 5, 2);
  b.wall(0, 0, 46, 14, 1); b.p('cha_candles2', 4, 8).p('cha_candles', 11, 8).p('cha_saint', 15.5, 10).p('cha_chandelier', 22, 1, { ceil: 1 }).p('cha_weed', 33, 14).p('cha_weed2', 40, 14).p('cha_weed', 22, 14).p('cha_lilies', 30, 9.8).p('cha_lilies', 38, 9.8).p('cha_tomb', 36, 14, { back: 1 }); b.l(28, 5, AQUA, 170).l(38, 12, AQUA, 130).l(7, 4, GOLD, 120);
  b.e('phone', 7, 8, { n: 9 }).e('drowned', 35, 14).e('cherub', 30, 4).e('coin', 28, 12, { v: 20 });
});
room('h7', 'cha', -384, 64, 44, 17, { name: 'n_h7', boss: 'mother', water: 13.5, wmax: 8, wn: [8, 1, 8, 4] }, b => {
  b.shell(1, 2).floor(14).exitR(10); b.plat(7, 9, 6).plat(31, 9, 6); b.wall(0, 0, 44, 14, 1); b.p('cha_altar', 22, 14, { back: 1 }).p('cha_candles', 14, 14).p('cha_candles', 30, 14).p('cha_column', 5, 14, { back: 1 }).p('cha_column', 39, 14, { back: 1 }).p('cha_chandelier', 12, 1, { ceil: 1 }).p('cha_chandelier', 32, 1, { ceil: 1 }).p('cha_lilies', 10, 13.9).p('cha_lilies', 35, 13.9);
  b.l(22, 5, VIO, 240, { sh: 0, i: .6 }).l(8, 7, AQUA, 190, { sh: 0, i: .7 }).l(36, 7, AQUA, 190, { sh: 0, i: .7 }).beam(17, 0, 10, 14, MOON, .22, 0);
  b.e('boss', 15, 14, { b: 'mother' }).e('charm', 22, 14, { a: 'clapper', boss: 'mother' }).e('slot', 26, 14, { boss: 'mother' });
});
// ============================ THE ROOT CELLAR ============================
room('k1', 'cel', -100, 53, 40, 34, { name: 'n_k1' }, b => {
  b.shell(2, 2).floor(31); b.air(18, 0, 4, 4); b.exitR(27); b.solid(2, 2, 12, 8).solid(26, 2, 12, 6).solid(2, 10, 6, 5).plat(16, 11, 8).solid(26, 15, 12, 3).plat(17, 19, 6).solid(2, 20, 10, 3).plat(14, 25, 6).plat(24, 28, 5);
  b.wall(0, 0, 40, 31, 1); b.p('cel_roots', 9, 10, { ceil: 1 }).p('cel_roots', 30, 8, { ceil: 1 }).p('cel_fungus', 33, 15).p('cel_fungus', 6, 20).p('cel_support', 27, 31, { back: 1 }).p('cel_ribs', 10, 31, { back: 1 }).p('cel_lantern', 34, 31); b.l(33, 13, GRN, 140).l(6, 18, GRN, 130).l(34, 28, GOLD, 130, { flick: .2 }).l(20, 2, FOG, 170); b.beam(17, 0, 6, 28, FOG, .3, 0);
  b.e('phone', 31, 31, { n: 6 }).e('rotter', 33, 15).e('spitter', 7, 20).e('rotter', 12, 31).e('coin', 4, 9, { v: 0 });
  b.e('charm', 30, 15, { a: 'thorn' });
});
room('k2', 'cel', -60, 70, 80, 17, { name: 'n_k2' }, b => {
  b.shell(2, 2).floor(14).exitL(10).exitR(10); b.air(16, 14, 9, 2).spike(16, 15, 9); b.solid(32, 11, 9, 3); b.air(48, 14, 10, 2).spike(48, 15, 10).solid(52, 12, 2, 4); b.solid(66, 10, 6, 4); b.solid(28, 2, 8, 3).solid(60, 2, 12, 3);
  b.wall(0, 0, 80, 14, 2); b.p('cel_cart', 9, 14, { back: 1 }).p('cel_ribs', 36, 11, { back: 1 }).p('cel_fungus', 28, 14).p('cel_roots', 32, 5, { ceil: 1 }).p('cel_support', 44, 14, { back: 1 }).p('cel_fungus', 61, 14).p('cel_bones', 69, 10).p('cel_roots', 65, 5, { ceil: 1 }).p('cel_fungus', 76, 14).p('cel_support', 5, 14, { back: 1 }); b.l(28, 12, GRN, 130).l(61, 12, GRN, 130).l(20, 11, GRN, 120).l(53, 10, GRN, 120).l(76, 12, GRN, 110); b.beam(8, 2, 6, 12, SOD, .2, .2);
  b.e('rotter', 29, 14).e('spitter', 38, 11).e('rotter', 45, 14).e('spitter', 53, 12).e('rotter', 62, 14).e('spitter', 70, 10).e('coin', 40, 10, { v: 30 }).e('barrel', 43, 14).e('ammo', 6, 14, { n: 2, hid: 1 });
  b.e('charm', 68, 10, { a: 'cylinder' });
});
room('k3', 'cel', 20, 53, 34, 51, { name: 'n_k3' }, b => {
  b.shell(2, 2).floor(48); b.air(13, 0, 4, 4); b.exitL(27).exitR(10).exitR(44, 4, 5).root(30, 44, 3, 4); b.solid(0, 31, 12, 3).solid(24, 14, 10, 2); b.solid(16, 26, 4, 2).solid(24, 22, 4, 2).solid(12, 19, 6, 2).plat(18, 16, 5).plat(4, 14, 6).plat(12, 9, 7).plat(19, 5, 4).plat(18, 35, 6).plat(8, 40, 6).plat(20, 44, 6);
  b.wall(0, 0, 34, 48, 3); b.p('cel_roots', 22, 2, { ceil: 1 }).p('cel_fungus', 4, 31).p('cel_fungus', 27, 14).p('cel_ribs', 14, 48, { back: 1 }).p('cel_fungus', 24, 48).p('cel_lantern', 9, 31).p('cel_bones', 6, 48); b.l(4, 29, GRN, 120).l(27, 12, GRN, 130).l(24, 46, GRN, 150).l(9, 28, GOLD, 110).l(15, 2, TEAL, 120).l(8, 42, GRN, 100);
  b.e('spitter', 26, 22).e('rotter', 28, 14).e('rotter', 14, 48).e('spitter', 10, 48).e('rotter', 20, 48).e('coin', 6, 13, { v: 40 }).e('tip', 27, 48, { t: 'tip_root' });
});
room('k4', 'cel', 54, 53, 42, 17, { name: 'n_k4' }, b => {
  b.shell(2, 2).floor(14).exitL(10); b.solid(26, 11, 10, 3).plat(10, 9, 7); b.wall(0, 0, 42, 14, 1); b.p('cel_lab', 38, 14, { back: 1 }).p('cel_fungus', 18, 14).p('cel_fungus', 29, 11).p('cel_roots', 12, 2, { ceil: 1 }).p('cel_ribs', 14, 14, { back: 1 }); b.l(18, 12, GRN, 130).l(31, 7, GRN, 170).l(6, 8, SOD, 110);
  b.e('relic', 31, 11, { a: 'rotgun' }).e('ambush', 31, 11, { need: 'rotgun', ks: ['rotter', 'rotter', 'rotter', 'spitter'], at: [[8, 14], [16, 14], [22, 14], [38, 14]] });
});
room('k5', 'cel', 54, 87, 62, 17, { name: 'n_k5' }, b => {
  b.shell(2, 2).floor(14).exitL(10).exitR(10); b.solid(16, 12, 10, 2).solid(20, 10, 6, 2); b.wall(0, 0, 62, 14, 3); b.p('cel_ribs', 12, 14, { back: 1 }).p('cel_ribs', 32, 14, { back: 1 }).p('cel_bones', 22, 10).p('cel_brazier', 40, 14).p('cel_brazier', 54, 14).p('cel_skulls', 47, 14, { back: 1 }).p('cel_roots', 28, 2, { ceil: 1 }).p('cel_xbeam', 58, 14, { back: 1 }).p('cel_stalag', 6, 14, { back: 1 }); b.l(40, 11, FIRE, 160, { flick: .25 }).l(54, 11, FIRE, 160, { flick: .25 }).l(10, 11, GRN, 120);
  b.e('spitter', 23, 10).e('rotter', 14, 14).e('butcher', 31, 14).e('phone', 47, 14, { n: 7 }).e('heart', 4, 14, { n: 3, hid: 1 });
  b.e('charm', 21, 10, { a: 'blood' });
});
room('k6', 'arena', 116, 87, 56, 17, { name: 'n_k6', boss: 'harvest' }, b => {
  b.shell(1, 2).floor(14).exitL(10); b.plat(10, 9, 6).plat(40, 9, 6); b.wall(0, 0, 56, 14, 1); b.p('cel_xbeam', 14, 14, { back: 1 }).p('cel_xbeam', 28, 14, { back: 1 }).p('cel_xbeam', 42, 14, { back: 1 }).p('cel_skulls', 21, 14, { back: 1 }).p('cel_skulls', 35, 14, { back: 1 }).p('cel_chainstone', 50, 14); b.l(14, 8, FIRE, 190, { flick: .3 }).l(28, 8, FIRE, 190, { flick: .3 }).l(42, 8, FIRE, 190, { flick: .3 });
  b.e('boss', 38, 14, { b: 'harvest' });
});
export const order = list;
export const at = (x, y) => list.find(r => x >= r.wx && x < r.wx + r.w && y >= r.wy && y < r.wy + r.h);
// sanity check used by the tests: every opening must meet an opening
export function check() { const bad = []; const open = (r, x, y) => { const v = r.t[y * r.w + x]; return v === 0 || v === 2 || v === 4 || v === 5; }; for (const r of list) { for (let y = 0; y < r.h; y++) for (const [x, dx] of [[0, -1], [r.w - 1, 1]]) if (open(r, x, y)) { const n = at(r.wx + x + dx, r.wy + y); if (!n || !open(n, r.wx + x + dx - n.wx, r.wy + y - n.wy)) bad.push(`${r.id} side ${dx > 0 ? 'R' : 'L'} row ${y} -> ${n?.id}`); } } for (const a of list) for (const b of list) if (a.id < b.id && a.wx < b.wx + b.w && b.wx < a.wx + a.w && a.wy < b.wy + b.h && b.wy < a.wy + a.h) bad.push(`overlap ${a.id} ${b.id}`); return bad; }
