// node build.js "4:30 AM": puts the app's own face and clothes (phrase-to-seed) and show.js into the page
const fs=require('fs'),path=require('path'),P='/mnt/project-files/phrase-to-seed/',w={};
new Function('window',fs.readFileSync(P+'shared/styles.js','utf8'))(w);const s=w.SHARED_STYLES,c=s.clothes;
c.layers=require('./suit.js');
for(const l of c.layers)if((l.part==='shirt'||l.part==='jacket')&&l.kind!=='dots')l.pts=l.pts.map(p=>p[1]>=4.3?[p[0],p[1]+6]:p);   // here his clothes run on past the rim
// the suit is much bigger than his head was given before (Ofir 04:44): one unit is SUIT_PX on the 360 circle, was 11
const SUIT_PX=17.5;c.edge=.15;c.crown=1.2;c.px=SUIT_PX;
delete s.face.note;const S={pair:(process.env.PAIR||'#1C2840,#C8D3EA').split(','),marbles:['#C8DDEA','#EAC8CF','#D7C8EA','#DBEAC8','#F0EDC2'],face:s.face,eyelids:{...s.eyelids,note:undefined},clothes:{...c,note:undefined}};
// two small mends of the app's drawing, to carry over when this is built: no faint ring is left where a lid or a cheek covers the eye
let f=fs.readFileSync(P+'js/circle-face.js','utf8');const mend=(a,z)=>{if(!f.includes(a))throw 'circle-face.js changed: '+a;f=f.replace(a,z)};
mend("x.fillStyle = ink; x.fill(); x.clip();","x.fillStyle = ink; if (shut < .97) x.fill(); x.clip();");
// a ring of the page's own colour where a closing lid covers the eye's edge
mend("      x.restore(); }\n","      x.restore(); x.save(); x.strokeStyle = back || dark; x.lineWidth = 1.4; x.lineCap = 'butt'; const a = Math.asin(cl(side, -1, 1)); if (t > .02 && side > -1) { x.beginPath(); x.arc(ex, cy, e + .4, Math.PI - a, a + TAU); x.stroke(); } x.restore(); }\n");
// nothing is drawn over his eyes when he smiles (Ofir 2026-12-26 04:44): the line with p.low goes
{const n=f.length;f=f.replace(/^.*if \(p\.low > 0\).*\n/m,'');if(f.length===n)throw 'no low line'}
// the jacket's own tone: on a dark screen a little lighter than the screen, so that it is a solid suit; on a light screen the dark ink
mend("tone.tie = on","tone.suit = L ? blend(page, ink, SUIT) : ink; tone.tie = on");
// the thin edge round what is measured in eyes goes by the eye, not by the suit's bigger unit
mend("rim = CL.edge * c;","rim = l.edge === 'ink' ? .17 * e : .1 * e;");
mend("  function dress(","  const SUIT = .27, blend = (a, b, t) => '#' + [1, 3, 5].map(i => Math.round(parseInt(a.slice(i, i + 2), 16) * (1 - t) + parseInt(b.slice(i, i + 2), 16) * t).toString(16).padStart(2, '0')).join('');\n  function dress(");
// an open mouth is a line round the page's own colour, not a filled shape (Ofir 04:56)
mend("line(M.w, path, edge); if (!edge && p.mo > .02) { x.fillStyle = ink; x.fill(); }","if (!edge && p.mo > .02) { x.beginPath(); path(); x.fillStyle = back || dark; x.fill(); } line(M.w, path, edge);");
const EYE=process.env.EYE||'B';
if(EYE!=='A')mend("x.beginPath(); x.arc(...at(ex, p.px * F.look, p.py * F.look), p.pr * e, 0, TAU); x.fillStyle = dark; x.fill();","x.beginPath(); x.arc(ex, cy, e * .83, 0, TAU); x.fillStyle = dark; x.fill(); x.beginPath(); x.arc(...at(ex, p.px * F.look, p.py * F.look), p.pr * e * (EYEK), 0, TAU); x.lineWidth = .17 * e; x.strokeStyle = x.fillStyle = ink; ".replace('EYEK',EYE==='B'?'.8':'.62')+(EYE==='B'?"x.stroke();":"x.fill();"));
const d=__dirname,put={'/*TIME*/':process.argv[2]||'','/*STYLES*/':'window.SHARED_STYLES='+JSON.stringify(S)+';','/*FACE*/':f,'/*SHOW*/':fs.readFileSync(path.join(d,'show.js'),'utf8')};
let h=fs.readFileSync(path.join(d,'page.src.html'),'utf8');for(const k in put)h=h.split(k).join(put[k]);h=h.replace(/__EYE__/g,EYE);fs.writeFileSync(path.resolve(d,process.env.OUT||'../saver-show-preview.html'),h);console.log(h.length);
