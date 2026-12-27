// What dying gives you: a small permanent gain every time, one scar to choose, and a grudge against whatever did it
import { O } from './opt.js';
// key -> highest rank and what a rank is worth (v is only for the text)
export const SC = { knit: { n: 5, v: 15 }, edge: { n: 5, v: 10 }, lead: { n: 5, v: 12 }, thick: { n: 5, v: 7 }, quick: { n: 5, v: 6 }, feet: { n: 5, v: 4 }, thirst: { n: 5, v: 2 }, ember: { n: 5, v: 1 }, flask: { n: 5, v: 10 }, spite: { n: 5, v: 12 }, stub: { n: 3, v: 15 }, jaw: { n: 5, v: 20 } };
export const KEYS = Object.keys(SC);
let P = null; export const setP = s => { P = s; }; export const rk = (k, s = P) => s?.sc?.[k] || 0;
export const shown = (k, r) => k === 'thick' ? Math.round((1 - .93 ** r) * 100) : SC[k].v * r;
export const fill = s => { s.sc ||= {}; s.grd ||= {}; if (s.hard === undefined) s.hard = O.scars ? s.deaths || 0 : 0; s.dealt ||= 0; };
export const hardDmg = n => Math.min(n, 10) * .02 + Math.min(Math.max(n - 10, 0), 20) * .01; // up to +40%
export const hardHp = n => Math.min(n, 30) * 2;
export const grudge = (k, s = P) => Math.min(4, s?.grd?.[k] || 0) * .15;
export const total = s => KEYS.reduce((a, k) => a + rk(k, s), 0);
export function dmgMul(e, melee) { if (!P) return 1; return (1 + hardDmg(P.hard || 0)) * (1 + (melee ? .10 * rk('edge') : .12 * rk('lead'))) * (1 + grudge(e.k)); }
export const takeMul = () => .93 ** rk('thick');
export function add(s, k, n = 1) { const o = rk(k, s), r = Math.max(0, Math.min(SC[k].n, o + n)), d = r - o; if (!d) return 0; s.sc[k] = r; if (!r) delete s.sc[k]; if (k === 'knit') { s.max += 15 * d; s.hp = Math.max(1, Math.min(s.max, s.hp + Math.max(0, 15 * d))); } if (k === 'ember') { s.mash += 10 * d; s.ash = Math.min(s.mash, s.ash + Math.max(0, 10 * d)); } return d; }
export function harden(s, n = 1) { const a = hardHp(s.hard); s.hard += n; s.max += hardHp(s.hard) - a; }
export function wipe(s) { for (const k of KEYS) add(s, k, -9); s.max -= hardHp(s.hard); s.hard = 0; s.hp = Math.min(s.hp, s.max); s.grd = {}; s.pend = null; }
export function deal(s, not = []) { const L = KEYS.filter(k => rk(k, s) < SC[k].n), a = L.filter(k => !not.includes(k)), b = L.filter(k => not.includes(k)), o = []; for (const l of [a, b]) while (o.length < 3 && l.length) o.push(l.splice(Math.random() * l.length | 0, 1)[0]); return o; }
