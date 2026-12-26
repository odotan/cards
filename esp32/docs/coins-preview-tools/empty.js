const {run,ev,tap,shot,T,els}=require('./sim.js');run(.1);ev('pointerdown',0,-.6);ev('pointerup',0,-.6);run(4);
let k=0;while(T.outs().length&&k++<30){const b=T.outs().sort((a,b)=>a.y-b.y)[0],f=[b.x,b.y];ev('pointerdown',...f);for(let i=1;i<=20;i++){ev('pointermove',f[0]*(1-i/20),f[1]+(-.85-f[1])*i/20);run(1/60)}if(k===3)shot('em-held');run(.15);ev('pointerup',0,-.85);run(.8)}console.log('left',T.outs().length,'after',k,'drags');run(1);shot('em-main');tap(0,-.88);run(4);shot('em-up');
const c=T.ins()[2];tap(c.x,c.y);run(2);tap(0,.9);run(3.5);shot('em-one');
