d=open('/mnt/project-files/puck-firmware/docs/dome-preview.html').read()
i=d.index("const DOME={"); j=d.index("// ---------- the puck: 360 by 360"); core=d[i:j].rstrip()
s=open('page7.src.html').read()
def r(a,b,n=1):
    global s
    assert s.count(a)==n,(a,s.count(a)); s=s.replace(a,b)
r("/* ---------- drawing ---------- */","""/* ---------- the dome (docs/dome-build.md version 3; DOME to tone() are its own code) ----------
   Coins curve from half way out, the screen from 0.82, each in two tones of its own color, lit from the upper left. */
"""+core+"""
let dome = 2; const pics = new Map();
// one ready picture for a color: whole is a marble, color and all; otherwise only the two tones, see-through, to lay over a screen's color
function pic(col, whole) {
  const key = col + dome + whole; if (pics.has(key)) return pics.get(key);
  const n = whole ? 256 : 720, v = document.createElement('canvas'); v.width = v.height = n; const g = v.getContext('2d'), I = g.createImageData(n, n), c = rgb(col), T = [tone(c, -1), tone(c, 1)], D = whole ? DOME.marble : DOME.glass;
  for (let y = 0, i = 0; y < n; y++) for (let q = 0; q < n; q++, i += 4) { const u = (q + .5) / n * 2 - 1, w = (y + .5) / n * 2 - 1, k = curve(u, w, D) * DOME.strengths[dome], t = T[k > 0 ? 1 : 0], a = Math.abs(k), rnd = (q * 7 + y * 13) % 16 / 16;
    for (let e = 0; e < 3; e++) I.data[i + e] = whole ? Math.floor(lerp(c[e], t[e], a) + rnd) : t[e]; I.data[i + 3] = whole ? 255 * cl((1 - Math.hypot(u, w)) * n / 2 + .5) : Math.floor(255 * a + rnd * (a > 0)); }
  g.putImageData(I, 0, 0); if (pics.size > 80) pics.delete(pics.keys().next().value); pics.set(key, v); return v;
}
function marble(r, col) { if (!dome) return disc(0, 0, r, col); x.drawImage(pic(col, true), -r * S, -r * S, 2 * r * S, 2 * r * S); }
function glass(col, a = 1) { if (!dome || a <= 0) return; const g = x.globalAlpha; x.globalAlpha = g * a; x.drawImage(pic(col, false), -S, -S, 2 * S, 2 * S); x.globalAlpha = g; }   // the dome belongs to the screen, not to a circle that slides under it

/* ---------- drawing ---------- */""")
r("const c = mix(b.fill, b.inverse_fill, b.lit), i = mix","const i = mix")
r("if (b.turns) x.rotate(b.a); disc(0, 0, b.r, c); logo(","const g = x.globalAlpha; if (b.lit < 1) marble(b.r, b.fill); if (b.lit > 0) { x.globalAlpha = g * b.lit; marble(b.r, b.inverse_fill); x.globalAlpha = g; }\n  if (b.turns) x.rotate(b.a); logo(")
r("disc(0, U.y, U.r, INK); disc(0, M.y, M.r, PAPER);","const lay = (c, f) => { x.save(); clip(c); f(); x.restore(); };\n  disc(0, U.y, U.r, INK); lay(U, () => glass(INK)); disc(0, M.y, M.r, PAPER); lay(M, () => glass(PAPER));")
r("arrow('Your wallet', NEXT[1], BELOW); });","}); if (go < .5) { x.save(); clip(M); x.beginPath(); x.arc(0, (M.y + BELOW[1] * M.r) * S, ARC.r * M.r * S, 0, 7); x.clip(); glass(NEXT[0]); x.restore(); }\n  inside(M, () => { x.beginPath(); x.arc(0, 0, S, 0, 7); x.clip(); arrow('Your wallet', NEXT[1], BELOW); });")
r("disc(0, U.y, U.r, mix(INK, PAPER, t)); x.restore();","disc(0, U.y, U.r, mix(INK, PAPER, t)); clip(U); glass(INK, 1 - t); glass(PAPER, t); x.restore();")
r("mix(b.inverse_fill, light, clamp(e * 2, 0, 1))); if (e < .6) return;\n  const f = (e - .6) / .4;","mix(b.inverse_fill, light, clamp(e * 2, 0, 1))); if (e < .6) return;\n  const f = (e - .6) / .4; x.globalAlpha = f; glass(light); x.globalAlpha = 1;")
r("x.globalAlpha = f; disc(0, ARC.top + ARC.r, ARC.r, PAPER); arrow('Addresses'","x.globalAlpha = f; disc(0, ARC.top + ARC.r, ARC.r, PAPER); x.save(); x.beginPath(); x.arc(0, BELOW[1] * S, ARC.r * S, 0, 7); x.clip(); glass(PAPER); x.restore(); arrow('Addresses'")
r('<h2>The drawer','<div class="row pick" id="dome" role="group" aria-label="Dome"><span>Dome</span></div>\n<h2>The drawer')
r("h2{margin:55vh","/* the app's picker: plain numbers, the one on is bigger, with a mark, in a gray circle */\n.pick{align-items:center;gap:6px}.pick button{padding:0;width:44px;font-size:14px;border-radius:50%}\nh2{margin:55vh")
r("button[aria-pressed=true]{background:color-mix(in srgb,var(--ink) 18%,transparent)}","button[aria-pressed=true]{background:#5A5F6ACC;color:#fff}")
r("$('five').onclick","const setDome = k => { dome = k; for (const b of $('dome').querySelectorAll('button')) { const on = +b.dataset.k === k; b.setAttribute('aria-pressed', on); b.textContent = +b.dataset.k ? b.dataset.k + (on ? '\\u00d7' : '') : 'Off'; } };\nfor (let k = 0; k < 4; k++) { const b = document.createElement('button'); b.type = 'button'; b.dataset.k = k; b.onclick = () => setDome(k); $('dome').append(b); } setDome(2);\n$('five').onclick")
k=s.index('<p id="news">');e=s.index('</p>',k); s=s[:k]+'<p id="news">Version 8, Dec 26 at 03:16. New: the coins and the screen are domed, each in its own color. Change how much under the circle.'+s[e:]
open('page.src.html','w').write(s)
t=open('sim.js').read()
if 'createElement' not in t:
    t=t.replace("global.document={","global.document={createElement:n=>n==='canvas'?createCanvas(1,1):{dataset:{},setAttribute(){}},")
    t=t.replace("els[i]??={setAttribute(k,v){this[k]=v}}","els[i]??={setAttribute(k,v){this[k]=v},kids:[],append(b){this.kids.push(b)},querySelectorAll(){return this.kids}}")
open('sim.js','w').write(t)
