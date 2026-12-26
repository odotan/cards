const {run,ev,shot,T,els}=require('./sim.js');run(.1);ev('pointerdown',0,-.6);ev('pointerup',0,-.6);run(5);
console.log(els.rim.kids.map(b=>b.textContent+b['aria-pressed']).join(' '),els.dome.kids.map(b=>b.textContent+b['aria-pressed']).join(' '));
const o=T.outs().sort((a,b)=>a.r-b.r);console.log('smallest',o.slice(0,3).map(b=>b.id+' '+(b.r*2*174).toFixed(0)+'px '+b.x.toFixed(2)+','+b.y.toFixed(2)).join(' | '));
for(const k of [0,1,2]){els.rim.kids[k].onclick();const t=process.hrtime.bigint();run(.05);console.log(els.rim.kids[k].textContent,Number(process.hrtime.bigint()-t)/1e6|0,'ms');shot('e'+k+(process.argv[2]))}
els.dome.kids[3].onclick();for(const k of [0,1,2]){els.rim.kids[k].onclick();run(.05);shot('f'+k+(process.argv[2]))}
require('fs').writeFileSync('out/small.json',JSON.stringify(o.slice(0,2).map(b=>[b.x,b.y,b.r])));
