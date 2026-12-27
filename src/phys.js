// Movement constants + tile collision, shared by the game and the reachability test
import { T } from './rooms.js';
export const TS = 16;
export const C = { run: 132, acc: 1500, dec: 1900, air: 1050, g: 930, gUp: 860, gApex: 520, max: 420, jump: 350, cut: .45, coyote: .1, buf: .13, dash: 330, dashT: .27, dashCd: .38, dj: 300, wallSlide: 62, wjx: 185, wjy: 330, W: 13, HT: 44, HS: 25, hook: 520 };
const solid = v => v === 1 || v === 4 || v === 5 || v === 6;
export const isSolid = (r, tx, ty) => { if (tx < 0 || tx >= r.w) { return r.edge ? r.edge(tx, ty) : true; } if (ty < 0) return r.sky ? false : solid(r.t[tx]); if (ty >= r.h) return r.edge ? r.edge(tx, ty) : false; return solid(r.t[ty * r.w + tx]); };
export const tile = (r, tx, ty) => tx < 0 || ty < 0 || tx >= r.w || ty >= r.h ? 0 : r.t[ty * r.w + tx];
export function boxFree(r, x, y, w, h) { const x0 = Math.floor(x / TS), x1 = Math.floor((x + w - .01) / TS), y0 = Math.floor(y / TS), y1 = Math.floor((y + h - .01) / TS); for (let j = y0; j <= y1; j++) for (let i = x0; i <= x1; i++) if (isSolid(r, i, j)) return false; return true; }
// e: {x,y,w,h,vx,vy} top-left box. Returns flags on e: ground, wall(-1/0/1), ceil
export function move(r, e, dt, o = {}) {
  e.wall = 0; e.ceil = false; const wasG = e.ground; e.ground = false; let dx = e.vx * dt, dy = e.vy * dt; const step = 7;
  while (Math.abs(dx) > 1e-6) { const s = Math.max(-step, Math.min(step, dx)); dx -= s; if (boxFree(r, e.x + s, e.y, e.w, e.h)) e.x += s; else { let climbed = false; if (o.step && (wasG || e.vy >= 0)) { for (let k = 2; k <= o.step; k += 2) if (boxFree(r, e.x + s, e.y - k, e.w, e.h)) { e.x += s; e.y -= k; climbed = true; break; } } if (!climbed) { if (s > 0) e.x = Math.floor((e.x + e.w + s) / TS) * TS - e.w - .001; else e.x = Math.ceil((e.x + s) / TS) * TS + .001; if (!boxFree(r, e.x, e.y, e.w, e.h)) e.x -= s; e.wall = Math.sign(s); e.vx = 0; dx = 0; } } }
  while (Math.abs(dy) > 1e-6) { const s = Math.max(-step, Math.min(step, dy)); dy -= s; const ny = e.y + s; let hit = !boxFree(r, e.x, ny, e.w, e.h); if (!hit && s > 0 && !o.drop) { const ob = Math.floor((e.y + e.h - .01) / TS), nb = Math.floor((ny + e.h - .01) / TS); if (nb > ob || (e.y + e.h) % TS < .02) for (let i = Math.floor(e.x / TS); i <= Math.floor((e.x + e.w - .01) / TS); i++) if (tile(r, i, nb) === T.PLAT && e.y + e.h <= nb * TS + .02) { hit = true; e.onPlat = true; } }
    if (hit) { if (s > 0) { e.y = Math.floor((ny + e.h - .01) / TS) * TS - e.h; e.ground = true; } else { e.y = Math.ceil(ny / TS) * TS + .001; e.ceil = true; } e.vy = 0; dy = 0; } else e.y = ny; }
  if (e.ground) { e.onPlat = !Array.from({ length: Math.floor((e.x + e.w - .01) / TS) - Math.floor(e.x / TS) + 1 }, (_, k) => isSolid(r, Math.floor(e.x / TS) + k, Math.floor((e.y + e.h + 2) / TS))).some(Boolean); }
}
export function los(r, x0, y0, x1, y1) { const d = Math.hypot(x1 - x0, y1 - y0), n = Math.ceil(d / 8); for (let i = 1; i < n; i++) { const t = i / n; if (isSolid(r, Math.floor((x0 + (x1 - x0) * t) / TS), Math.floor((y0 + (y1 - y0) * t) / TS))) return false; } return true; }
export function ray(r, x, y, dx, dy, max) { for (let t = 0; t < max; t += 4) { if (isSolid(r, Math.floor((x + dx * t) / TS), Math.floor((y + dy * t) / TS))) return t; } return max; }
