import re,subprocess
s=open('page.src.html').read()
def r(a,b,n=1):
    global s
    assert s.count(a)==n,(s.count(a),a); s=s.replace(a,b)
# ---- the page
i=s.index("body{margin:0;padding:0 0 45vh"); j=s.index("</style>",i)
s=s[:i]+"""body{margin:0;overflow:hidden;background:var(--bg);color:var(--ink);font:500 16px/1.4 Inter,system-ui,sans-serif}
/* The settings on the left scroll by themselves, the circle on the right always stays in view (Ofir 2026-12-26 03:53). On a screen too narrow for both the circle stands on top */
#app{display:grid;grid-template-columns:clamp(140px,38vw,300px) minmax(0,1fr);height:100vh;height:100dvh}
#set{overflow-y:auto;overscroll-behavior:contain;padding:12px 0 30vh 12px}
#stage{display:grid;place-items:center;min-width:0;min-height:0}
canvas,iframe{display:block;width:min(100%,640px,100vh);width:min(100%,640px,100dvh);border:0}
canvas{aspect-ratio:1;touch-action:none;cursor:grab;-webkit-user-select:none;user-select:none;-webkit-tap-highlight-color:transparent}
iframe{height:min(100%,calc(100vw + 72px));max-height:712px}[hidden]{display:none!important}
@media(max-width:349px){#app{grid-template-columns:1fr;grid-template-rows:auto minmax(0,1fr)}#stage{order:-1}#set{padding-right:12px}canvas,iframe{width:min(100%,60vh)}}
#news{margin:0 0 12px;font-size:14px}
#set>div{margin:0 0 16px}
.name{display:flex;justify-content:space-between;align-items:baseline}
output{font-size:22px;font-weight:600;font-variant-numeric:tabular-nums}
.track{position:relative;height:44px;touch-action:none;cursor:pointer;-webkit-user-select:none;user-select:none;-webkit-tap-highlight-color:transparent}
.track::before{content:"";position:absolute;inset:20px 0;border-radius:2px;background:currentColor;opacity:.3}
.track i{position:absolute;top:9px;width:26px;height:26px;border-radius:50%;background:currentColor;left:calc((100% - 26px)*var(--at))}
/* the app's picker: plain numbers, the one on has a mark and stands in a gray circle */
.pick div{display:flex;flex-wrap:wrap}.pick button{padding:0;width:25%;max-width:44px;font-size:14px}.words button{width:auto;max-width:none;padding:0 12px}
button{font:inherit;color:inherit;background:none;border:0;min-height:44px;padding:0;border-radius:22px;cursor:pointer;text-align:left}.pick button{text-align:center}
button[aria-pressed=true]{background:#5A5F6ACC;color:#fff}
canvas:focus-visible,button:focus-visible,.track:focus-visible{outline:2px solid currentColor;outline-offset:-2px}
"""+s[j:]
i=s.index('<p id="news">'); j=s.index('<script src="https://cdn.jsdelivr',i); cv=re.search(r'<canvas.*?</canvas>',s).group(0)
t=subprocess.check_output("TZ=Asia/Jerusalem date -d '+2 min' +%H:%M",shell=True,text=True).strip()
pick=lambda id,name,cls='':f'<div class="pick{cls}" role="group" aria-label="{name}"><span>{name}</span><div id="{id}"></div></div>\n'
slide=lambda id,name:f'<div><div class="name"><span>{name}</span><output id="{id}-now"></output></div><div class="track" id="{id}" role="slider" tabindex="0" aria-label="{name}" aria-valuemin="1" aria-valuemax="25"><i></i></div></div>\n'
s=s[:i]+f"""<main id="app"><div id="set">
<p id="news">Version 16, Dec 26 at {t}. New: sliders for both edges, and the circle stays in view.</p>
"""+slide('rim','Coin edge')+slide('ring','Screen edge')+pick('dome','Dome')+pick('wheel','Address wheel',' words')+pick('top','More coins as',' words')+"""<div><button id="five" type="button">Remove five</button><br><button id="back" type="button">Put all back</button></div>
</div><div id="stage">"""+cv+"""<iframe id="older" src="drawer.html" title="The version before: a drawer at the top" loading="lazy" hidden></iframe></div></main>
"""+s[j:]
# ---- the light
i=s.index("// How wide the rounded edge is"); j=s.index("function marble(r, col)")
s=s[:i]+"""// How wide the rounded edge is, in percent of the whole width in from the rim, 1 to 25: the coins' and the screen's (Ofir 2026-12-26 03:51). The flat middle keeps its own color; the shine keeps the place in the edge that DOME gives it, at every width
const rounded = (percent, G) => { const w = percent / 50, k = w / (1 - G.from); return { from: 1 - w, shine: 1 - (1 - G.shine) * k, width: G.width * k }; };
let dome = 2, rim = 10, ring = 5; const pics = new Map();   // Ofir's picks: coins 10 percent (Medium, 03:43), the screen 5 (Thin, 03:50)
// curve() is a shine and a shade that depend only on how far out a spot is, times how much it faces the light. Both are worked out here once for every distance, each over the width of a dot, so that an edge only a dot wide stays smooth
const FINE = 4096; function ramps(D, n) {
  const lit = new Float32Array(FINE + 1), dim = new Float32Array(FINE + 1), hood = 1 - Math.sqrt(1 - DOME.steep ** 2);
  for (let i = Math.max(0, Math.floor((D.from - 2 / n) * FINE)); i <= FINE; i++) { let a = 0, b = 0; for (let m = -2; m <= 2; m++) { const r = Math.min(1, i / FINE + m * .4 / n); if (r <= D.from) continue; const u = (r - D.from) / (1 - D.from) * DOME.steep; a += Math.exp(-(((r - D.shine) / D.width) ** 2)) * Math.min(1, u * 4); b += (1 - Math.sqrt(1 - u * u)) / hood; } lit[i] = a / 5; dim[i] = b / 10; }
  return [lit, dim];
}
// one ready picture for a color: whole is a marble, color and all; otherwise only the two tones, see-through, to lay over a screen's color. Only the edge is worked out dot by dot
const same = new Map();
function pic(col, whole, n = 720) {   // n: how many dots across it is made
  const key = col + whole + n; if (pics.has(key)) return pics.get(key);
  const v = document.createElement('canvas'); v.width = v.height = n; const g = v.getContext('2d'), I = g.createImageData(n, n), A = I.data, c = rgb(col), [deep, light] = [tone(c, -1), tone(c, 1)], D = rounded(whole ? rim : ring, whole ? DOME.marble : DOME.glass), inner = Math.max(0, D.from - 3 / n), [lx, ly] = DOME.light, much = DOME.strengths[dome];
  const shape = '' + whole + n; if (!same.has(shape)) same.set(shape, ramps(D, n)); const [lit, dim] = same.get(shape);
  if (whole) { g.fillStyle = col; g.fillRect(0, 0, n, n); const flat = g.getImageData(0, 0, 1, 1).data; new Uint32Array(A.buffer).fill(new Uint32Array(new Uint8ClampedArray(flat).buffer)[0]); }
  for (let y = 0; y < n; y++) { const w = (y + .5) / n * 2 - 1, skip = inner > Math.abs(w) ? Math.sqrt(inner * inner - w * w) : 0, from = Math.ceil((1 - skip) * n / 2), to = Math.floor((1 + skip) * n / 2);
    for (let q = 0; q < n; q++) { if (skip && q === from) q = Math.max(q, to); if (q >= n) break; const u = (q + .5) / n * 2 - 1, r = Math.hypot(u, w), at = r >= 1 ? FINE : Math.round(r * FINE), face = (u * lx + w * ly) / (r || 1), up = face > 0 ? face ** DOME.tight : 0, k = (lit[at] * up - dim[at] * (1 - face)) * much, t = k > 0 ? light : deep, a = Math.abs(k), rnd = (q * 7 + y * 13) % 16 / 16, i = (y * n + q) * 4;
      for (let e = 0; e < 3; e++) A[i + e] = whole ? Math.floor(lerp(c[e], t[e], a) + rnd) : t[e]; A[i + 3] = Math.floor(whole ? 255 * cl((1 - r) * n / 2 + .5) : 255 * a + rnd * (a > 0)); } }   // a marble ends at its edge; the screen is cut to its circle later
  g.putImageData(I, 0, 0); if (pics.size > 160) pics.delete(pics.keys().next().value); pics.set(key, v); return v;
}
const forget = whole => { for (const m of [pics, same]) for (const k of m.keys()) if (whole === undefined || k.includes('' + whole)) m.delete(k); };   // the light has changed: those pictures are made again
"""+s[j:]
# ---- no roundRect: older Safari does not have it
r("x.beginPath(); x.roundRect(-h * S, (y - h) * S, 2 * h * S, 2 * h * S, k * .006 * S); x.fill(); } }","x.fillRect(-h * S, (y - h) * S, 2 * h * S, 2 * h * S); } }")
# ---- the controls
i=s.index("function picker(id, steps, on, set) {"); j=s.index("scatter(); requestAnimationFrame",i)
s=s[:i]+"""function picker(id, steps, on, set, pressed) {
  const box = $(id), show = k => { set(k); for (const b of box.querySelectorAll('button')) { const q = +b.dataset.k; b.setAttribute('aria-pressed', q === k); b.textContent = steps[q] + (q === k && /\\d/.test(steps[q]) ? '\\u00d7' : ''); } };
  steps.forEach((_, k) => { const b = document.createElement('button'); b.type = 'button'; b.dataset.k = k; b.onclick = () => { show(k); if (pressed) pressed(); }; box.append(b); }); show(on);
}
// A slider from 1 to 25 percent: the knob goes to the finger and stays with it, and the page never moves with it
function slider(id, now, set) {
  const bar = $(id), show = v => { v = clamp(Math.round(v), 1, 25); if (v === now && bar.shown) return; bar.shown = true; now = v; bar.style.setProperty('--at', (v - 1) / 24); bar.setAttribute('aria-valuenow', v); bar.setAttribute('aria-valuetext', v + '%'); $(id + '-now').textContent = v + '%'; set(v); };
  const go = e => { const q = bar.getBoundingClientRect(); show(1 + 24 * (e.clientX - q.left - 13) / (q.width - 26)); }; let held = null;
  bar.addEventListener('pointerdown', e => { held = e.pointerId; bar.setPointerCapture(held); go(e); }); bar.addEventListener('pointermove', e => { if (e.pointerId === held) go(e); });
  for (const k of ['pointerup', 'pointercancel']) bar.addEventListener(k, () => { held = null; });
  bar.addEventListener('keydown', e => { const d = { ArrowRight: 1, ArrowUp: 1, ArrowLeft: -1, ArrowDown: -1 }[e.key]; if (d) { show(now + d); e.preventDefault(); } }); show(now);
}
slider('rim', rim, v => { rim = v; forget(true); }); slider('ring', ring, v => { ring = v; forget(false); });
let wanted = false;   // the address wheel was moved with no coin open: one opens, to show it
picker('dome', ['Off', '1', '2', '3'], 2, k => { dome = k; forget(); }); picker('wheel', WHEELS.map(q => q[0]), 0, k => { wheel = k; }, () => { if (!view) { wanted = true; open = false; touched = true; demo = null; } });
picker('top', ['Circle', 'Drawer'], 0, k => { cv.hidden = k === 1; $('older').hidden = k !== 1; });
$('five').onclick = () => { touched = true; demo = null; if (open) return; outs().filter(b => !view || b !== view.b).sort((a, b) => a.y - b.y).slice(0, 5).forEach(remove); };
$('back').onclick = () => { touched = true; ins().forEach((b, i) => { if (open) b.leave = .1 + i * .06; else { putBack(b); b.fall = 1.2; } }); };
"""+s[j:]
r("function tick(dt) {\n","function tick(dt) {\n  if (wanted && !view && !moving() && !open && !drag) { wanted = false; const l = outs(), b = l.find(q => q.id === 'btc') || l[0]; if (b) view = { b, e: 0, in: 0, k: 0, p: 0, to: 0 }; }\n")
r("dome + whole","dome + whole",0)
open('page.src.html','w').write(s)
t=open('sim.js').read()
t=t.replace("getElementById:i=>els[i]??={setAttribute","getElementById:i=>els[i]??={on:{},style:{setProperty(k,v){this[k]=v}},addEventListener(k,f){this.on[k]=f},setPointerCapture(){},getBoundingClientRect:()=>({left:0,width:120}),setAttribute").replace('typeof RINGS=="undefined"','typeof ring=="undefined"').replace("rounded,RINGS,DOME","rounded,DOME,ramps,pic,forget")
t=t.replace("module.exports={","const edge=(id,p)=>{const e={pointerId:7,clientX:13+94*(p-1)/24};els[id].on.pointerdown(e);els[id].on.pointerup(e)};\nmodule.exports={edge,")
open('sim.js','w').write(t)
