const {run,ev,tap,shot,T,els}=require('./sim.js');run(.1);ev('pointerdown',0,-.6);ev('pointerup',0,-.6);run(4);els.five.onclick();run(3);
let n=0;const f=s=>{for(let i=0;i<Math.round(s*25);i++){run(.04);shot('mv'+String(n++).padStart(3,'0'))}};
f(.4);tap(0,-.88);f(3.2);tap(0,.9);f(3.2);console.log(n);
