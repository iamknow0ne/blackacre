export const clamp = (x, a, b) => x < a ? a : x > b ? b : x, lerp = (a, b, t) => a + (b - a) * t, sign = Math.sign, rnd = (a = 1, b) => b === undefined ? Math.random() * a : a + Math.random() * (b - a), irnd = n => Math.random() * n | 0, pick = a => a[Math.random() * a.length | 0];
export const approach = (v, t, d) => v < t ? Math.min(v + d, t) : Math.max(v - d, t);
export const hex = h => { const n = parseInt(h.replace('#', ''), 16); return [(n >> 16) / 255, (n >> 8 & 255) / 255, (n & 255) / 255]; };
export const rng = s => () => { s |= 0; s = s + 0x6D2B79F5 | 0; let t = Math.imul(s ^ s >>> 15, 1 | s); t = t + Math.imul(t ^ t >>> 7, 61 | t) ^ t; return ((t ^ t >>> 14) >>> 0) / 4294967296; };
export const ov = (a, b) => a.x < b.x + b.w && a.x + a.w > b.x && a.y < b.y + b.h && a.y + a.h > b.y;
export const canvas = (w, h) => { const c = document.createElement('canvas'); c.width = w; c.height = h; const x = c.getContext('2d', { willReadFrequently: true }); x.imageSmoothingEnabled = false; return [c, x]; };
export const noise1 = (() => { const p = new Float32Array(512); for (let i = 0; i < 512; i++) p[i] = Math.random(); return t => { const i = Math.floor(t), f = t - i, u = f * f * (3 - 2 * f); return p[i & 511] * (1 - u) + p[i + 1 & 511] * u; }; })();
