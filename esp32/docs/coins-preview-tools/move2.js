const {run,ev,tap,shot,T}=require('./sim.js');run(.1);ev('pointerdown',0,-.6);ev('pointerup',0,-.6);run(4);
let n=0;const f=s=>{for(let i=0;i<Math.round(s*25);i++){run(.04);shot('mb'+String(n++).padStart(3,'0'))}};
const c=T.all.find(b=>b.id==='btc');tap(c.x,c.y);run(2.6);f(.6);tap(0,.9);f(3);console.log(n);
