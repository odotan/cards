// node build.js "4:30 AM": puts the app's own face and clothes (phrase-to-seed) and show.js into the page
const fs=require('fs'),path=require('path'),P='/mnt/project-files/phrase-to-seed/',w={};
new Function('window',fs.readFileSync(P+'shared/styles.js','utf8'))(w);const s=w.SHARED_STYLES,c=s.clothes;
c.layers=require('./suit.js');
// the suit is much bigger than his head was given before (Ofir 04:44): one unit is SUIT_PX on the 360 circle, was 11
const SUIT_PX=17.5;c.edge=.15;c.crown=.75;c.arch=1.75;c.px=SUIT_PX;
// his lashes are shorter now, so his brows sit closer over them; and his mouth a little nearer his nose, clear of the bow tie
s.face.brow.y_lash=-1.6;s.face.mouth.y_nose=2.02;
delete s.face.note;const set={};new Function('window',fs.readFileSync(P+'shared/settings.js','utf8'))(set);
const men={};new Function('window',fs.readFileSync(P+'shared/menu.js','utf8'))(men);const MENU=men.SHARED_MENU;
const S={fall_s:set.SHARED_SETTINGS.fall_time.default/100,pair:(process.env.PAIR||'#1C2840,#C8D3EA').split(','),times:{sleep_s:set.SHARED_SETTINGS.sleep_s.default,dim_s:set.SHARED_SETTINGS.dim_s.default,off_s:set.SHARED_SETTINGS.off_s.default},pairs:{Citrus:MENU.palette.pairs.Citrus},deep:['Glacier','Burgundy','Lavender','Sage','Citrus'].map(n=>MENU.palette.pairs[n][1]),marbles:['#C8DDEA','#EAC8CF','#D7C8EA','#DBEAC8','#F0EDC2'],face:s.face,eyelids:{...s.eyelids,note:undefined},clothes:{...c,note:undefined}};
// two small mends of the app's drawing, to carry over when this is built: no faint ring is left where a lid or a cheek covers the eye
let f=fs.readFileSync(P+'js/circle-face.js','utf8');const mend=(a,z)=>{if(!f.includes(a))throw 'circle-face.js changed: '+a;f=f.replace(a,z)};
mend("x.fillStyle = ink; x.fill(); x.clip();","x.fillStyle = ink; if (shut < .97) x.fill(); x.clip();");
// a ring of the page's own colour where a closing lid covers the eye's edge
mend("      x.restore(); }\n","      x.restore(); x.save(); x.strokeStyle = back || dark; x.lineWidth = 1.4; x.lineCap = 'butt'; const a = Math.asin(cl(side, -1, 1)); if (t > .02 && side > -1) { x.beginPath(); x.arc(ex, cy, e + .4, Math.PI - a, a + TAU); x.stroke(); } x.restore(); }\n");
// nothing is drawn over his eyes when he smiles (Ofir 2026-12-26 04:44): the line with p.low goes
{const n=f.length;f=f.replace(/^.*if \(p\.low > 0\).*\n/m,'');if(f.length===n)throw 'no low line'}
// the thin edge round what is measured in eyes goes by the eye, not by the suit's bigger unit
// a third number under 0: that share of the way up to the top of his head; with no brows the band still goes as high as CL.arch, or it would be flat
mend("w === 2 ?","w < 0 ? [cx + u * e, ey + (v + w * Math.max(top(h), CL.arch)) * e] : w === 2 ?");
mend("rim = CL.edge * c;","rim = l.edge === 'ink' ? .17 * e : .1 * e;");
// an open mouth is a line round the page's own colour, not a filled shape (Ofir 04:56)
mend("line(M.w, path, edge); if (!edge && p.mo > .02) { x.fillStyle = ink; x.fill(); }","if (!edge && p.mo > .02) { x.beginPath(); path(); x.fillStyle = back || dark; x.fill(); } line(M.w, path, edge);");
// the new lashes in place of the five sticks
{const a=f.indexOf('      if (h.lash) {'),b=f.indexOf('      if (h.brow) {');if(a<0||b<a)throw 'no lash';f=f.slice(0,a)+"      if (h.lash && !edge) { x.fillStyle = ink; lashes(x, (a, b) => at(ex, a, b), e, u, shut, lidY, p.lk ?? 1); }\n"+f.slice(b)}
// and the new nose in place of the curve
{const a=f.indexOf('    if (h.nose) {'),b=f.indexOf('    if (h.mouth) {');if(a<0||b<a)throw 'no nose';f=f.slice(0,a)+"    if (h.nose && !edge) { x.fillStyle = ink; nose(x, (a, b) => at(cx, a, b), e, p.nk ?? 1); }\n"+f.slice(b)}
mend("  function draw(x, cx,",fs.readFileSync(path.join(__dirname,'lash.js'),'utf8')+"  function draw(x, cx,");
// no dark edge round any part of him (Ofir 06:39, 06:41): only the pass that draws the lines
mend('for (const edge of [true, false])','for (const edge of [false])');
const d=__dirname,put={'/*TIME*/':process.argv[2]||'','/*STYLES*/':'window.SHARED_STYLES='+JSON.stringify(S)+';','/*FACE*/':f,'/*LIGHT*/':fs.readFileSync(path.join(d,'light.js'),'utf8'),'/*SHOW*/':fs.readFileSync(path.join(d,'show.js'),'utf8')};
let h=fs.readFileSync(path.join(d,'page.src.html'),'utf8');for(const k in put)h=h.split(k).join(put[k]);fs.writeFileSync(path.resolve(d,process.env.OUT||'../saver-show-preview.html'),h);console.log(h.length);
