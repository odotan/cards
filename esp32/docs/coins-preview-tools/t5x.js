const {run,ev,tap,shot,T,els}=require('./sim.js');const ok=(n,c)=>console.log(c?'ok  ':'FAIL',n);
run(.1);ev('pointerdown',0,-.6);ev('pointerup',0,-.6);run(4);const top=()=>T.outs().sort((a,b)=>a.y-b.y)[0];
const pull=(b,to,mid,n=25)=>{const f=[b.x,b.y];ev('pointerdown',...f);for(let i=1;i<=n;i++){ev('pointermove',f[0]+(to[0]-f[0])*i/n,f[1]+(to[1]-f[1])*i/n);run(1/60)}run(.35);mid&&mid();ev('pointermove',...to);ev('pointerup',...to)};
const vis=()=>T.ins().filter(b=>{const X=b.x*T.U.r,Y=b.y*T.U.r+T.U.y,R=b.r*T.U.r;return Math.hypot(X,Y)-R<1}).length;
tap(0,-.88);run(2.6);shot('a-empty-up');ok('went up',T.go===1&&T.open);tap(0,.88);run(2.6);ok('back down',T.go===0);
let b=top();pull(b,[.2,-.7],()=>shot('b-held-empty'));const ys=[];for(let i=0;i<10;i++){run(.05);if(i<3)shot('c-drop-'+i);ys.push((b.y*T.U.r+T.U.y).toFixed(2))}console.log('path up',ys.join(' '));run(2);ok('dropped',!b.out);ok('out of sight at rest',vis()===0);
b=top();pull(b,[.3,-.1]);run(2);ok('cancelled drag stays',b.out);
for(let k=0;k<5;k++){b=top();pull(b,[-.2+.1*k,-.72],k===4?()=>{shot('d-held-five');console.log('edges in view',vis())}:0);run(2)}
ok('six up',T.ins().length===6);ok('none in sight',vis()===0);shot('e-rest');
tap(0,-.88);for(const q of ['f-go1','f-go2','f-go3','f-go4','f-go5']){run(.4);shot(q)}let z=.5;while(!T.asleepIn&&z<6){run(1/60);z+=1/60}console.log('settles after the tap',z.toFixed(2));shot('g-up');
const fine=()=>T.ins().every((p,i,l)=>Math.hypot(p.x,p.y)+p.r<1.01&&Math.hypot(p.x,p.y-2.1233)>1.39+p.r-.01&&l.every(q=>q===p||Math.hypot(p.x-q.x,p.y-q.y)>p.r+q.r-.02));ok('all whole up there',fine());
let c=T.ins()[2];tap(c.x,c.y);run(.2);shot('h-tapped');run(.18);shot('h-through');run(2.6);ok('tap returns it',c.out);console.log('in main at',c.x.toFixed(2),c.y.toFixed(2));
c=T.ins()[0];pull(c,[.1,.75],()=>shot('i-drag-down'));run(2.6);ok('drag down returns it',c.out);
c=T.ins()[0];pull(c,[0,-.2]);run(1.5);ok('dropped up there stays',!c.out);
tap(0,.9);run(2.6);ok('home again',T.go===0);ok('none in sight',vis()===0);run(1.5);shot('j-home');ok('main ok',T.outs().every(p=>Math.hypot(p.x,p.y)+p.r<1.01));
// throw
let n=0;for(let k=0;k<4;k++){b=T.outs().filter(b=>Math.abs(b.x)<.4).sort((a,b)=>a.y-b.y)[0];const f=[b.x,b.y];ev('pointerdown',...f);for(let i=1;i<=4;i++){ev('pointermove',f[0]*(1-.06*i),f[1]-.075*i);if(i<4)run(1/60)}ev('pointerup',f[0]*.76,f[1]-.3);run(2);if(!b.out)n++}console.log('throws in',n,'of 4');
while(T.outs().length>0){els.five.onclick();run(.6)}run(2.6);ok('all up, none seen',vis()===0);shot('k-none-left');tap(0,-.88);z=0;while((!T.asleepIn||z<.7)&&z<6){run(1/60);z+=1/60}console.log('16 settle',z.toFixed(2),fine(),'top',Math.min(...T.ins().map(b=>b.y-b.r)).toFixed(2));shot('l-sixteen');
c=T.ins()[3];const was=[c.id,c.x,c.y,c.r,T.asleepIn];tap(c.x,c.y);run(1.5);ok('one back of 16',c.out,0);if(!c.out)console.log('INFO',JSON.stringify([was,c.x,c.y,c.r,c.leave,c.exit,c.vy,T.open,T.go]));els.back.onclick();run(4);tap(0,.9);run(5);ok('all home',T.outs().length===16);shot('m-all');c=T.all[1];tap(c.x,c.y);run(2.6);ok('address',T.view);shot('n-address');tap(0,.87);run(2.6);ok('closed',!T.view);
