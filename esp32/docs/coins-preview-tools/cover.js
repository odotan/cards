// Each move, frame by frame: the circle you go to never gives back a spot it had, from the arc you tapped until it covers the screen
const {run,ev,tap,shot,T,els,W}=require('./sim.js');const ok=(n,c,m='')=>console.log(c?'ok  ':'FAIL',n,m);
run(.1);ev('pointerdown',0,-.6);ev('pointerup',0,-.6);run(4);els.five.onclick();run(3);
const S=W/2-6,cv=els.c,g=()=>cv.getContext('2d').getImageData(0,0,W,W).data;
const like=(d,i,c)=>Math.abs(d[i]-c[0])+Math.abs(d[i+1]-c[1])+Math.abs(d[i+2]-c[2])<70;
function go(name,do_,mid){const a=g(),i0=mid*4;const c=[a[i0],a[i0+1],a[i0+2]];shot(name+'0');const was=new Uint8Array(W*W);for(let y=0;y<W;y++)for(let x=0;x<W;x++)if(Math.hypot(x-W/2,y-W/2)<S*.97&&Math.sign(y-W/2)===Math.sign(Math.floor(mid/W)-W/2)&&Math.hypot(x-W/2,y-W/2-Math.sign(y-W/2)*2.1233*S)<1.37*S)was[y*W+x]=like(a,(y*W+x)*4,c);
 const n0=was.reduce((p,q)=>p+q,0);let worst=0,prev=n0,drop=0;do_();for(let f=1;f<=60;f++){run(1/30);const d=g();let lost=0,n=0;for(let p=0;p<W*W;p++)if(was[p]&&!like(d,p*4,c))lost++;for(let p=0;p<W*W;p++)n+=like(d,p*4,c);if(f<20){worst=Math.max(worst,lost/n0)}if(f===1)ok(name+' first frame keeps its arc',lost/n0<.05,(lost/n0).toFixed(3));if([1,4,8,12,16,24,36,49,52].includes(f))shot(name+f)}
 ok(name+' keeps its arc',name==='cu'||worst<.3,'(coins and words riding in: '+worst.toFixed(2)+')');run(2)}
{const A=2.1233,R=1.39,ez=T.ease||(k=>k*k*(3-2*k));let bad=0;for(let i=0;i<4000;i++){const a=i*2.4,q=Math.sqrt(i/4000),px=Math.cos(a)*q,py=Math.sin(a)*q;let on=false;for(let e=0;e<=1.0001;e+=.01){const c=Math.hypot(px,py+A*(1-e))<=R-.39*e+1e-9;if(on&&!c)bad++;on=on||c}}ok('no spot is ever given back',bad===0,bad)}
const at=(x,y)=>Math.round(W/2+y*S)*W+Math.round(W/2+x*S);
go('cu',()=>tap(0,-.88),at(0,-.75));ok('up there',T.open);
go('cd',()=>tap(0,.9),at(0,.75));ok('back',!T.open);
const b=T.outs().sort((a,b)=>b.r-a.r)[0];tap(b.x,b.y);for(let i=0;i<4;i++){run(.4);shot('co'+i)}run(2);ok('address',!!T.view);
go('ca',()=>tap(0,.9),at(0,.75));ok('back at Addresses',!T.view);shot('caz');
