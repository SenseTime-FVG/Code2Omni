/*! anidoodle v0.10.2, Copyright 2026 Alex Greenshpun, Apache-2.0. Compiled with a Code2Omni canvas adapter. See LICENSE and NOTICE. */
var AnidoodleHalftone = (() => {
  var __defProp = Object.defineProperty;
  var __getOwnPropDesc = Object.getOwnPropertyDescriptor;
  var __getOwnPropNames = Object.getOwnPropertyNames;
  var __hasOwnProp = Object.prototype.hasOwnProperty;
  var __export = (target, all) => {
    for (var name in all)
      __defProp(target, name, { get: all[name], enumerable: true });
  };
  var __copyProps = (to, from, except, desc) => {
    if (from && typeof from === "object" || typeof from === "function") {
      for (let key of __getOwnPropNames(from))
        if (!__hasOwnProp.call(to, key) && key !== except)
          __defProp(to, key, { get: () => from[key], enumerable: !(desc = __getOwnPropDesc(from, key)) || desc.enumerable });
    }
    return to;
  };
  var __toCommonJS = (mod) => __copyProps(__defProp({}, "__esModule", { value: true }), mod);

  // experiments/art/scripts/art/anidoodle-original.mjs
  var anidoodle_original_exports = {};
  __export(anidoodle_original_exports, {
    print: () => print
  });

  // experiments/art/assets/upstream/anidoodle/core.ts
  var rng = (seed) => {
    let a = seed >>> 0;
    return () => {
      a = a + 1831565813 | 0;
      let t = Math.imul(a ^ a >>> 15, 1 | a);
      t = t + Math.imul(t ^ t >>> 7, 61 | t) ^ t;
      return ((t ^ t >>> 14) >>> 0) / 4294967296;
    };
  };
  var noiseCache = /* @__PURE__ */ new Map();
  var table = (seed) => {
    let t = noiseCache.get(seed);
    if (!t) {
      const r = rng(seed * 7919 + 13), perm = new Uint16Array(512), gx = new Float32Array(256), gy = new Float32Array(256);
      const p = Array.from({ length: 256 }, (_, i) => i);
      for (let i = 255; i > 0; i--) {
        const j = Math.floor(r() * (i + 1));
        [p[i], p[j]] = [p[j], p[i]];
      }
      for (let i = 0; i < 512; i++) perm[i] = p[i & 255];
      for (let i = 0; i < 256; i++) {
        const a = r() * Math.PI * 2;
        gx[i] = Math.cos(a);
        gy[i] = Math.sin(a);
      }
      t = { perm, gx, gy };
      noiseCache.set(seed, t);
    }
    return t;
  };
  var noise2 = (seed, x, y, px = 0, py = 0) => {
    const { perm, gx, gy } = table(seed);
    const x0 = Math.floor(x), y0 = Math.floor(y), fx = x - x0, fy = y - y0;
    const w = (v, p) => (p > 0 ? (v % p + p) % p : v) & 255;
    const g = (ix, iy, dx, dy) => {
      const h = perm[perm[w(ix, px)] + w(iy, py)];
      return gx[h] * dx + gy[h] * dy;
    };
    const sx = fx * fx * (3 - 2 * fx), sy = fy * fy * (3 - 2 * fy);
    const a = g(x0, y0, fx, fy), b = g(x0 + 1, y0, fx - 1, fy), c = g(x0, y0 + 1, fx, fy - 1), d = g(x0 + 1, y0 + 1, fx - 1, fy - 1);
    return a + sx * (b - a) + sy * (c + sx * (d - c) - (a + sx * (b - a)));
  };
  var fractal = (seed, x, y, fx, fy, oct, tile = 0) => {
    let sum = 0, amp = 1, px = tile ? Math.max(1, Math.round(fx * tile)) : 0, py = tile ? Math.max(1, Math.round(fy * tile)) : 0;
    let kx = tile ? px / tile : fx, ky = tile ? py / tile : fy;
    for (let o = 0; o < oct; o++) {
      sum += noise2(seed + o * 101, x * kx, y * ky, px, py) * amp;
      amp *= 0.5;
      kx *= 2;
      ky *= 2;
      px *= 2;
      py *= 2;
    }
    return (sum + 1) / 2;
  };

  // experiments/art/assets/upstream/anidoodle/halftoneKit.ts
  var clamp = (v, a = 0, b = 1) => Math.max(a, Math.min(b, v));
  var newTone = (w, h, W, H) => ({ w, h, W, H, k: new Float32Array(w * h), s: new Float32Array(w * h) });
  var toneAt = (t, ch, x, y) => {
    const fx = clamp(x / t.W * t.w - 0.5, 0, t.w - 1.001), fy = clamp(y / t.H * t.h - 0.5, 0, t.h - 1.001), i = Math.floor(fx), j = Math.floor(fy), u = fx - i, v = fy - j, a = j * t.w + i;
    return (ch[a] * (1 - u) + ch[a + 1] * u) * (1 - v) + (ch[a + t.w] * (1 - u) + ch[a + t.w + 1] * u) * v;
  };
  var screenDots = (b, pitch, ang, tone, gain, fan = 0) => {
    const a = ang * Math.PI / 180, c = Math.cos(a), sn = Math.sin(a), cx = (b.x0 + b.x1) / 2, cy = (b.y0 + b.y1) / 2, R = Math.hypot(b.x1 - b.x0, b.y1 - b.y0) / 2 + pitch, out = [];
    for (let u = -R; u <= R; u += pitch) for (let v = -R; v <= R; v += pitch) {
      const x = cx + u * c - v * sn, y = cy + u * sn + v * c;
      if (x < b.x0 - pitch || x > b.x1 + pitch || y < b.y0 - pitch || y > b.y1 + pitch) continue;
      const t = clamp(tone(x, y));
      if (t < 0.045) continue;
      const r = pitch * (Math.sqrt(t / Math.PI) + 0.17 * t * t * t) + gain * (0.5 + 2 * t * (1 - t));
      out.push([x + (x - b.x0) * fan, y, r]);
    }
    return out;
  };
  var inkDots = (c, dots, seed) => {
    c.beginPath();
    for (const [x, y, r] of dots) {
      if (r < 0.35) continue;
      const h = Math.abs(Math.sin(x * 12.9898 + y * 78.233 + seed) * 43758.5453), n = 7, a0 = h % 1 * 6.283;
      for (let k = 0; k <= n; k++) {
        const a = a0 + k / n * 6.283, w = 1 + 0.14 * Math.sin(a * 2 + h) + 0.08 * Math.sin(a * 3 + h * 1.7), px = x + Math.cos(a) * r * w, py = y + Math.sin(a) * r * w;
        k ? c.lineTo(px, py) : c.moveTo(px, py);
      }
      c.closePath();
    }
    c.fill();
  };
  var plateLayer = (env, key, dots, color, spread, seed) => {
    let L = env.cache.get(key);
    if (L) return L;
    const DW = Math.round(env.W * env.scale), DH = Math.round(env.H * env.scale), k = env.scale;
    L = env.canvas(DW, DH);
    const c = L.ctx;
    c.setTransform(k, 0, 0, k, 0, 0);
    c.fillStyle = color;
    inkDots(c, dots, seed);
    const q = Math.max(1, Math.round(DW / (spread * k * 2.2))), qh = Math.max(1, Math.round(q * DH / DW)), S = env.canvas(q, qh);
    S.ctx.imageSmoothingEnabled = true;
    S.ctx.drawImage(L.canvas, 0, 0, q, qh);
    c.setTransform(1, 0, 0, 1, 0, 0);
    c.globalCompositeOperation = "destination-over";
    c.globalAlpha = 0.5;
    c.imageSmoothingEnabled = true;
    c.drawImage(S.canvas, 0, 0, DW, DH);
    c.globalAlpha = 1;
    c.globalCompositeOperation = "source-over";
    env.cache.set(key, L);
    return L;
  };
  var NEWSPRINT = "#e6dfcc";
  var newsprint = (env, key) => {
    let L = env.cache.get(key);
    if (L) return L;
    const W = env.W, H = env.H, k = env.scale;
    L = env.canvas(Math.round(W * k), Math.round(H * k));
    const c = L.ctx;
    c.setTransform(k, 0, 0, k, 0, 0);
    c.fillStyle = NEWSPRINT;
    c.fillRect(0, 0, W, H);
    const img = c.getImageData(0, 0, L.canvas.width, L.canvas.height), d = img.data, n = L.canvas.width;
    for (let y = 0; y < L.canvas.height; y += 1) for (let x = 0; x < n; x += 1) {
      const v = fractal(301, x / k, y / k, 6e-3, 6e-3, 3) - 0.5, g = fractal(302, x / k, y / k, 0.35, 0.35, 1) - 0.5, p = (y * n + x) * 4, o = v * 16 + g * 7;
      d[p] += o;
      d[p + 1] += o;
      d[p + 2] += o * 1.2;
    }
    c.putImageData(img, 0, 0);
    c.setTransform(k, 0, 0, k, 0, 0);
    const r = rng(303), area = W * H;
    for (let i = 0; i < area / 900; i++) {
      const x = r() * W, y = r() * H, len = 1.5 + Math.pow(r(), 3) * 12, a = r() * 6.283, bend = (r() - 0.5) * 0.9, dark = r() < 0.8;
      c.strokeStyle = dark ? `rgba(92,78,58,${0.1 + r() * 0.22})` : `rgba(250,246,236,${0.3 + r() * 0.4})`;
      c.lineWidth = 0.35 + r() * 0.5;
      c.beginPath();
      c.moveTo(x, y);
      c.quadraticCurveTo(x + Math.cos(a + bend) * len * 0.5, y + Math.sin(a + bend) * len * 0.5, x + Math.cos(a) * len, y + Math.sin(a) * len);
      c.stroke();
    }
    for (let i = 0; i < area / 6e4; i++) {
      const x = r() * W, y = r() * H, s = 0.6 + r() * 1.1;
      c.fillStyle = `rgba(70,55,40,${0.25 + r() * 0.3})`;
      c.beginPath();
      c.ellipse(x, y, s, s * (0.4 + r() * 0.5), r() * 3, 0, 6.283);
      c.fill();
    }
    env.cache.set(key, L);
    return L;
  };

  // experiments/art/scripts/art/anidoodle-original.mjs
  var hosts = /* @__PURE__ */ new WeakMap();
  function layer(width, height) {
    const canvas = typeof OffscreenCanvas === "function" ? new OffscreenCanvas(width, height) : document.createElement("canvas");
    canvas.width = width;
    canvas.height = height;
    return { canvas, ctx: canvas.getContext("2d", { willReadFrequently: true }) };
  }
  function host(ctx, W, H, pitch) {
    let env = hosts.get(ctx);
    if (!env || env.W !== W || env.H !== H || pitch !== env.pitch) {
      const w = Math.max(2, Math.ceil(2 * W / pitch)), h = Math.max(2, Math.ceil(2 * H / pitch));
      env = {
        W,
        H,
        pitch,
        scale: 1,
        cache: /* @__PURE__ */ new Map(),
        canvas: layer,
        original: layer(w, h),
        tone: newTone(w, h, W, H)
      };
      hosts.set(ctx, env);
    }
    return env;
  }
  function separate(env, source) {
    const { original: { ctx }, tone } = env;
    const { w, h, k, s } = tone;
    ctx.fillStyle = "#fff";
    ctx.fillRect(0, 0, w, h);
    ctx.imageSmoothingQuality = "high";
    ctx.drawImage(source, 0, 0, w, h);
    const rgba = ctx.getImageData(0, 0, w, h).data;
    for (let i = 0, p = 0; i < k.length; ++i, p += 4) {
      const r = rgba[p] / 255, g = rgba[p + 1] / 255, b = rgba[p + 2] / 255;
      s[i] = clamp((r - 0.55 * g - 0.45 * b - 0.05) * 1.21);
      k[i] = 0.89 * Math.pow(clamp(1 - (0.29 * r + 0.56 * g + 0.15 * b) - 0.38 * s[i]), 1.75);
    }
  }
  function print(ctx, source = ctx.canvas, { pitch = 5.2 } = {}) {
    const { width: W, height: H } = ctx.canvas;
    if (source.width !== W || source.height !== H || W < 2 || H < 2)
      throw new RangeError("Input and output must have the same canvas size (at least 2 by 2)");
    if (!Number.isFinite(pitch) || pitch < 2 || pitch > 64 || Math.hypot(W, H) / pitch > 1600)
      throw new RangeError("Choose a pitch between 2 and 64 with at most 1600 dots per diagonal");
    const env = host(ctx, W, H, pitch);
    separate(env, source);
    const { tone } = env;
    const bounds = { x0: 0, y0: 0, x1: W, y1: H };
    const plate = (channel, angle, gain, fan, ink, spread, seed) => {
      const dots = screenDots(bounds, pitch, angle, (x, y) => toneAt(tone, channel, x, y), gain, fan);
      const rendered = plateLayer(env, "ink", dots, ink, spread, seed);
      env.cache.delete("ink");
      return rendered.canvas;
    };
    ctx.save();
    try {
      ctx.setTransform(1, 0, 0, 1, 0, 0);
      ctx.globalAlpha = 1;
      ctx.globalCompositeOperation = "source-over";
      ctx.drawImage(newsprint(env, "stock").canvas, 0, 0);
      ctx.globalCompositeOperation = "multiply";
      ctx.drawImage(plate(tone.s, 15, 0.3, 16e-4, "#e86a2c", 0.8, 11), 1, 2);
      ctx.drawImage(plate(tone.k, 45, 0.42, 0, "#1d1a17", 0.9, 7), 0, 0);
    } finally {
      ctx.restore();
    }
  }
  return __toCommonJS(anidoodle_original_exports);
})();
