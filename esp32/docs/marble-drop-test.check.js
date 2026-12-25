const fs=require('fs'),s=fs.readFileSync('index.html','utf8').match(/<script>\n([\s\S]*?)<\/script>/)[1];
const ctx=new Proxy({},{get:(o,k)=>k in o?o[k]:()=>{},set:(o,k,v)=>(o[k]=v,true)});
const els={};global.window=global;global.devicePixelRatio=1;global.document={getElementById:i=>els[i]??={clientWidth:390,clientHeight:436,getContext:()=>ctx,addEventListener(){},value:0}};
global.ResizeObserver=class{observe(){}};let raf;global.requestAnimationFrame=f=>raf=f;
eval(s);
const run=n=>{for(let i=0;i<n;i++)T.step()};
for(const el of [0,.5,1]){T.set(30,el);T.drop();T.only();const b=T.balls[0];b.x=0;b.y=-.3;b.out=false;let floor=null,ys=[],pv=0,peaks=[];for(let i=0;i<960*(el==1?20:3);i++){pv=b.vy;T.step();if(floor===null&&pv>0&&b.vy<=0.3&&i>10){floor=b.y;console.log(' fall time',(i/960).toFixed(3),'expected',Math.sqrt(2*(floor+.3)/32.7).toFixed(3))}if(pv<0&&b.vy>=0)peaks.push(((floor-b.y)/(floor+.3)).toFixed(3))}console.log('e',el,'peaks',peaks.slice(0,5).join(' '),'... last',peaks.slice(-1)[0],'n',peaks.length)}
for(const el of [0,.3,.5,.9]){T.set(30,el);T.drop();let t=0;for(;t<20;t+=.05){run(48);if(T.balls.every(b=>Math.hypot(b.vx,b.vy)<.03))break}
 const p=T.balls.map(b=>[b.x,b.y]);run(960);const mv=Math.max(...T.balls.map((b,i)=>Math.hypot(b.x-p[i][0],b.y-p[i][1])));console.log('e',el,'rest after',t.toFixed(2),'s; drift in next s (px of 390)',(mv*390).toFixed(2),'all inside',T.balls.every(b=>Math.hypot(b.x,b.y)<.5))}
T.set(30,.5);for(const [vx,vy] of [[8,0],[-14,-3],[2,-12],[14,5]]){T.drop();T.only();const b=T.balls[0];b.x=0;b.y=0;b.out=1;b.fly=0;b.vx=vx;b.vy=vy;let mx=0,t=0;for(let i=0;i<960*6;i++){T.step();mx=Math.max(mx,Math.hypot(b.x,b.y));if(Math.hypot(b.x,b.y)>.5)t=i/960}console.log('throw',vx,vy,'farthest',mx.toFixed(2),'last outside',t.toFixed(2),'inside',Math.hypot(b.x,b.y)<.5)}
T.set(30,1);T.drop();run(960*3);const E=T.energy();run(960*30);console.log('five at 1: energy change',((T.energy()-E)/Math.abs(E)).toFixed(4),'inside',T.balls.every(b=>Math.hypot(b.x,b.y)<.55));
