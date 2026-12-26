// node build.js "4:30 AM": puts the app's own face and clothes (phrase-to-seed) and show.js into the page
const fs=require('fs'),path=require('path'),P='/mnt/project-files/phrase-to-seed/',w={};
new Function('window',fs.readFileSync(P+'shared/styles.js','utf8'))(w);const s=w.SHARED_STYLES,c=s.clothes;
for(const l of c.layers)if((l.part==='shirt'||l.part==='jacket')&&l.kind==='fill')l.pts=l.pts.map(p=>p[1]>4?[p[0],p[1]+6]:p);   // here his clothes run on past the rim
delete s.face.note;const S={pair:['#1C2840','#C8D3EA'],marbles:['#C8DDEA','#EAC8CF','#D7C8EA','#DBEAC8','#F0EDC2'],face:s.face,eyelids:{...s.eyelids,note:undefined},clothes:{...c,note:undefined}};
// two small mends of the app's drawing, to carry over when this is built: no faint ring is left where a lid or a cheek covers the eye
let f=fs.readFileSync(P+'js/circle-face.js','utf8');const mend=(a,z)=>{if(!f.includes(a))throw 'circle-face.js changed: '+a;f=f.replace(a,z)};
mend("x.fillStyle = ink; x.fill(); x.clip();","x.fillStyle = ink; if (shut < .97) x.fill(); x.clip();");
mend("      x.restore(); }\n","      x.restore(); x.save(); x.strokeStyle = back || dark; x.lineWidth = 1.4; x.lineCap = 'butt'; const a = Math.asin(cl(side, -1, 1)), b = Math.asin(cl(mx(1.2, .5, p.low), -1, 1)); if (t > .02 && side > -1) { x.beginPath(); x.arc(ex, cy, e + .4, Math.PI - a, a + TAU); x.stroke(); } if (p.low > .4) { x.beginPath(); x.arc(ex, cy, e + .4, b, Math.PI - b); x.stroke(); } x.restore(); }\n");
const d=__dirname,put={'/*TIME*/':process.argv[2]||'','/*STYLES*/':'window.SHARED_STYLES='+JSON.stringify(S)+';','/*FACE*/':f,'/*SHOW*/':fs.readFileSync(path.join(d,'show.js'),'utf8')};
let h=fs.readFileSync(path.join(d,'page.src.html'),'utf8');for(const k in put)h=h.split(k).join(put[k]);fs.writeFileSync(path.join(d,'../saver-show-preview.html'),h);console.log(h.length);
