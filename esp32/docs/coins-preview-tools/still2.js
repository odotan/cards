const {run,ev,tap,shot,T,els}=require('./sim.js');run(.1);ev('pointerdown',0,-.6);ev('pointerup',0,-.6);run(4);
const go=(b,hold)=>{const f=[b.x,b.y];ev('pointerdown',...f);for(let i=1;i<=20;i++){ev('pointermove',f[0]+(.15-f[0])*i/20,f[1]+(-.68-f[1])*i/20);run(1/60)}run(.4);if(hold)shot(hold);ev('pointerup',.15,-.68);run(2)};
const top=()=>T.outs().sort((a,b)=>a.y-b.y)[0];for(let k=0;k<4;k++)go(top());go(T.outs().find(b=>b.id==='btc'),'d1');tap(0,-.88);run(4);shot('d2');
for(const k of [0,1,3]){els.dome.kids[k].onclick();run(.1);shot('d-dome'+k)}
