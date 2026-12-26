const {run,ev,tap,shot,T,els}=require('./sim.js');run(.1);ev('pointerdown',0,-.6);ev('pointerup',0,-.6);run(4);
const c=T.all.find(b=>b.id==='eth');tap(c.x,c.y);for(let i=0;i<5;i++){run(i<3?.5:.22);shot('ad'+i)}run(1);tap(0,.9);for(let i=5;i<10;i++){run([.2,.7,.7,.45,.25][i-5]);shot('ad'+i)}
run(2);const b=T.outs().sort((a,b)=>a.y-b.y)[0],f=[b.x,b.y];ev('pointerdown',...f);for(let i=1;i<=20;i++){ev('pointermove',f[0]+(.3-f[0])*i/20,f[1]+(-.3-f[1])*i/20);run(1/60)}run(.4);shot('ad-held');ev('pointerup',.3,-.3);
