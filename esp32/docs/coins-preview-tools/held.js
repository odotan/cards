const {run,ev,shot,T,tap}=require('./sim.js');run(.1);ev('pointerdown',0,-.6);ev('pointerup',0,-.6);run(4);
const hold=(b,x,y,n)=>{const f=[b.x,b.y];ev('pointerdown',...f);for(let i=1;i<=20;i++){ev('pointermove',f[0]+(x-f[0])*i/20,f[1]+(y-f[1])*i/20);run(1/60)}run(.5);shot(n)};
hold(T.outs().sort((a,b)=>a.y-b.y)[0],.3,-.2,'h0');ev('pointermove',0,-.85);run(.1);ev('pointerup',0,-.85);run(3);
tap(0,-.93);run(5);shot('h1');const c=T.ins()[0];if(c){hold(c,.3,.2,'h2')}
