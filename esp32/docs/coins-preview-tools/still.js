const {run,ev,tap,shot,T}=require('./sim.js');run(.1);ev('pointerdown',0,-.6);ev('pointerup',0,-.6);run(4);
for(let k=0;k<5;k++){const b=T.outs().sort((a,b)=>a.y-b.y)[0],f=[b.x,b.y];ev('pointerdown',...f);for(let i=1;i<=20;i++){ev('pointermove',f[0]*(1-i/20),f[1]+(-.74-f[1])*i/20);run(1/60)}run(.2);ev('pointerup',0,-.74);run(2)}
shot('1');tap(0,-.88);run(4);shot('2');
