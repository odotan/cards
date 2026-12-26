// Copied Dec 26 from ../connected-circles-map-preview.html, version 18 (task 2), and fitted: screens with something on them, a button beside Back, and room for him
// ---------- where things are, in radii of the glass, from its middle, down being more
const ARC={r:1.39,peek:.2667}; // the arc back: bottom_arc in shared/styles.js, and how far it peeks in. At the bottom of every screen, with nothing else there (Ofir 2026-12-26 06:45: "let's keep it back at the bottom")
const SIZES={Small:[.4,.267],Medium:[.48,.36],Large:[.58,.46]}; // [radius, how far it peeks in]; never under the bottom arc's own 48 px
let size='Large',puck=true,here=HOME; // size: Settings > Edge circles
const lerp=(a,b,t)=>a+(b-a)*t,cl=(v,a=0,b=1)=>Math.max(a,Math.min(b,v)),soft=t=>(t=cl(t),t*t*(3-2*t));
const shape=k=>{if(k.size)return{r:k.size};const [R,D]=SIZES[size],r=R*k.mul,d=Math.max(.267,D*k.mul);return{r,d,m:1+r-d}};
// ---------- gravity: a screen's circles come in at the top, one after another, and fall until they touch each other, Back's arc or the rim.
// One that peeks in stays that far out and rolls down along the rim. Worked out once for a screen, so they always end in the same places.
const FALL={time:.5,bounce:.25,gap:.014,apart:.08,enter:.62,calm:[1,3],calm_at:.8,most:3}; // enter: how far left or right of the top they come in, in radians; time: motion's fall across the glass, s; gap: left between two; apart: s between two; calm: drag, before and after calm_at seconds of its own fall; from 1.3 s on, three times the pull and enough drag to come to rest without swinging
// where the circle that n came from stands, seen from n: a direction, and its arc there.
const wrap=a=>Math.atan2(Math.sin(a),Math.cos(a));
// the arc back, out of the way outside. The swipe that brings it in is up; no arrow is drawn (Ofir 03:30: "Let's remove the arrow")
const arcOf=(out=0)=>({x:0,y:1+ARC.r-ARC.peek+out,r:ARC.r}),SWIPE=[0,-1];
const falls=new Map();
function fall(n){const key=size+' '+n.id;if(falls.has(key))return falls.get(key);
 // the ones at the rim find their places first; the ones inside fall between them
 const rims=n.kids.filter(k=>!k.size&&!k.arc),ins=n.kids.filter(k=>k.size),A=settle(n,rims,[]),end=A[A.length-1],B=settle(n,ins,rims.map((k,i)=>({x:end[i][0],y:end[i][1],r:shape(k).r})));
 const f={s:B.length/240,path:B,at:(k,a)=>{if(!k.size)return end[rims.indexOf(k)];const i=ins.indexOf(k),u=cl(a)*(B.length-1),q=Math.floor(u),P=B[q][i],Q=B[Math.min(q+1,B.length-1)][i];return[lerp(P[0],Q[0],u-q),lerp(P[1],Q[1],u-q)]}};
 falls.set(key,f);return f}
function settle(n,kids,fixed){if(!kids.length)return[[]];const G=4/FALL.time**2,H=1/240,g=FALL.gap;let left=0,right=0;
 // each comes in left or right of the top, further round if the arc stands there. Nothing else ever lies there, on Home neither
 const stand=[arcOf(),...fixed],enter=(sd,m,rr)=>{let a=FALL.enter;while(a<2.2&&[m,(m+1+rr)/2,1.04+rr].some(q=>stand.some(c=>Math.hypot(Math.sin(sd*a)*q-c.x,-Math.cos(a)*q-c.y)<rr+c.r+g*2)))a+=.04;return a};
 const all=kids.map((k,i)=>{const s=shape(k),w=s.r,m=s.m||1-s.r,al=enter(-1,m,w),ar=enter(1,m,w);let sd=left<=right?-1:1;if((sd<0?al:ar)>1.7&&(sd<0?ar:al)<1.7)sd=-sd;if(sd<0)left+=w;else right+=w;const a=sd*(sd<0?al:ar),far=1+s.r+.04;const from=a=>({x:Math.sin(a)*far,y:-Math.cos(a)*far,ex:Math.sin(a)*m,ey:-Math.cos(a)*m});return{k,...s,...from(a),other:[from(sd<0?ar:-al),...[.45,-.45,.3,-.3,.15,-.15,0].filter(a=>!stand.some(c=>Math.hypot(Math.sin(a)*m-c.x,-Math.cos(a)*m-c.y)<w+c.r+g*2)).map(from)],vx:0,vy:0,at:i?9:0}});
 const path=[],snap=()=>path.push(all.map(o=>[o.x,o.y]));snap();
 const hold=(o,t)=>{const into=(t-o.at)/.16;if(!o.d&&into>1){o.inside=true;return}const L=Math.hypot(o.x,o.y),m=lerp(1+o.r+.04,o.m||1-o.r-g*1.5,soft(into)),ux=o.x/L,uy=o.y/L;o.x=ux*m;o.y=uy*m;const v=o.vx*ux+o.vy*uy;o.vx-=v*ux;o.vy-=v*uy};
 const bounce=(o,ux,uy,v)=>-v*(1+(v<-.8?FALL.bounce:0));
 for(let t=0,quiet=0;t<FALL.most&&quiet<.1;t+=H){let top=0;const next=all.find(o=>o.at===9),on=all.filter(o=>t>=o.at);
  const clear=e=>on.every(o=>Math.hypot(o.x-e.ex,o.y-e.ey)>o.r+next.r+g),gone=t-on[on.length-1].at;
  const free=next&&gone>.55&&!clear(next)&&next.other.find(clear);if(free){Object.assign(next,free);const i=all.indexOf(next);path.forEach(q=>q[i]=[next.x,next.y])} // its side is taken: it comes in on the other, or nearer the top
  if(next&&gone>=FALL.apart&&clear(next)){next.at=t;on.push(next)}
  for(const o of on){o.vy+=G*H*(t>1.3?3:1);const f=Math.exp(-(t>1.3?12:t-o.at>FALL.calm_at?FALL.calm[1]:FALL.calm[0])*H);o.vx*=f;o.vy*=f;o.x+=o.vx*H;o.y+=o.vy*H;}
  for(let it=0;it<12;it++){
   for(let i=0;i<on.length;i++)for(let j=i+1;j<on.length;j++){const a=on[i],b=on[j],dx=b.x-a.x,dy=b.y-a.y,L=Math.hypot(dx,dy)||1e-6,o=a.r+b.r+g-L;if(o<=0)continue;const ux=dx/L,uy=dy/L,wa=1/a.r**2,wb=1/b.r**2,W=wa+wb;
     a.x-=ux*o*wa/W;a.y-=uy*o*wa/W;b.x+=ux*o*wb/W;b.y+=uy*o*wb/W;const v=(b.vx-a.vx)*ux+(b.vy-a.vy)*uy;if(v<0){const q=bounce(0,ux,uy,v)/W;a.vx-=ux*q*wa;a.vy-=uy*q*wa;b.vx+=ux*q*wb;b.vy+=uy*q*wb}}
   for(const o of on){for(const c of stand){const dx=o.x-c.x,dy=o.y-c.y,L=Math.hypot(dx,dy),e=o.r+c.r+g-L;if(e>0){const ux=dx/L,uy=dy/L;o.x+=ux*e;o.y+=uy*e;const v=o.vx*ux+o.vy*uy;if(v<0){const q=bounce(0,ux,uy,v);o.vx+=ux*q;o.vy+=uy*q}}}
    if(o.inside){const L=Math.hypot(o.x,o.y),e=L-(1-o.r-g*1.5);if(e>0){const ux=o.x/L,uy=o.y/L;o.x-=ux*e;o.y-=uy*e;const v=o.vx*ux+o.vy*uy;if(v>0){const q=bounce(0,ux,uy,-v);o.vx-=ux*q;o.vy-=uy*q}}}
    hold(o,t)}}
  const now=all.map(o=>[o.x,o.y]),was=path[path.length-1];now.forEach((q,i)=>top=Math.max(top,Math.hypot(q[0]-was[i][0],q[1]-was[i][1])/H));path.push(now);quiet=on.length===all.length&&top<.05?quiet+H:0}
 return path}
const place=k=>{if(k.fixed)return k.fixed;if(k.arc)return{...arcOf(),d:ARC.peek};if(k.from)return go?.out&&k.p?.kids[0]&&!k.p.kids[0].from?place(k.p.kids[0]):k.from==='act'?(go?.from?.low?arcOf():go?.from?.side?.fixed||{x:.3,y:.9,r:.16}):{x:0,y:-.55,r:.2};const [px,py]=fall(k.up).at(k,1),s=shape(k);return{x:px,y:py,r:s.r,d:s.d}};
// ---------- the film from one screen to the next: one move, z from 0, the screen A, to 1, the screen B that one of A's circles leads to. Going back is the same film the other way round.
// (Ofir 2026-12-26 06:32: "we can have the drop to the bottom happen at the same time that the new screen is coming in")
// B comes from exactly where its circle shows and grows, on top; A gives way, shrinks and curves along the rim to its arc at the bottom. The two always touch along one line, B's edge, so
// that nothing ever shows between them: it starts as the edge of B's circle, straightens as that circle grows past the glass, and ends as the edge of A's arc.
// Everything else goes at the same time: A's other circles leave, B's come in, and all of it comes to rest in the same frame.
const TIME={move:1.28,edge:.32},PART={turn:.12,round:.46,flat:.82,leave:.5,edge:.5,drop:.38}; // s: a move; a changed setting. Parts of a move: when the line starts to turn; until when it is B's round edge, and from when A's; by when A's edge circles are out; when B's edge circles, and the ones inside it, start to come in
// the line: direction a from the middle, how far out it stands there, d, and how round it is, k: B is a disc of 1/k behind it, or, below 0, A one of -1/k in front of it
function line(B,z){const b=place(B),q=arcOf(),m=Math.hypot(b.x,b.y),a1=Math.atan2(q.y,q.x),a0=m<.001?a1:Math.atan2(-b.y,-b.x),L=Math.hypot(q.x,q.y),k=z<PART.round?lerp(1/b.r,.9,z/PART.round):lerp(.9,-1/q.r,soft((z-PART.round)/(PART.flat-PART.round)));
 return{a:a0+wrap(a1-a0)*soft((z-PART.turn)/(1-PART.turn)),d:lerp(b.r-m,L-q.r,z),k:Math.abs(k)<.003?(k<0?-.003:.003):k,a1,q}}

// ---------- drawing
const c=document.getElementById('c'),x=c.getContext('2d'),box=document.getElementById('s'),TAU=Math.PI*2;
// writing is always set at 100 px and scaled, because browsers round fonts of a fraction of a pixel
const FONT='600 100px Inter,system-ui,sans-serif',wide=s=>{x.font=FONT;return x.measureText(s).width/100};
const write=(w,X,Y,f)=>{x.save();x.translate(X,Y);x.scale(f/100,f/100);x.fillText(w,0,0);x.restore()};
// where a button's name goes: the break, place and size that keep it clear of its circle's edge and the glass's
const fits=new Map();
function fit(n,two){const key=size+' '+n.id,b=place(n);if(fits.has(key))return fits.get(key);let best={m:-9};
 for(let f=.089;f>.054&&best.m<0;f-=.004)for(const lines of n.w.length>2?[two,[n.w.slice(0,1),n.w.slice(1)],[n.w.slice(0,2),n.w.slice(2)]]:[two]){
  const W=Math.max(...lines.map(l=>wide(l.join(' '))))*f/2,H=lines.length*f*.54,try1=(X,Y)=>{const g=.95-Math.hypot(Math.abs(X)+W,Math.abs(Y)+H),i=b.r-.03-Math.hypot(Math.abs(X-b.x)+W,Math.abs(Y-b.y)+H),m=Math.min(g,i);if(m>best.m)best={m,f,lines,mx:X-b.x,my:Y-b.y}};
  if(!b.d)try1(b.x,b.y);else for(let i=-20;i<=20;i++)for(let j=-20;j<=20;j++)try1(b.x+i/20*b.r,b.y+j/20*b.r)}
 fits.set(key,best);return best}
// where a screen's own name (or his eyes) goes: as near the middle and as big as its circles leave room for
const heads=new Map();
function head(n,two){if(n.headAt)return{f:n.headAt[1],lines:[n.tw],mx:0,my:n.headAt[0]};const key=size+' '+n.id;if(heads.has(key))return heads.get(key);const ks=[...n.kids.map(place),...n.up?[arcOf()]:[]];let best;
 for(const f of[.15,.13,.115,.1])for(const lines of n.home?[two]:two.length>1?[two,[n.tw]]:[two]){const W=n.home?.35:Math.max(...lines.map(l=>wide(l.join(' '))))*f/2,H=n.home?.16:lines.length*f*.5;
  for(const[X,Y]of SPOTS){const far=Math.min(...ks.map(k=>Math.hypot(Math.max(0,Math.abs(k.x-X)-W),Math.max(0,Math.abs(k.y-Y)-H))-k.r),.93-Math.hypot(Math.abs(X)+W,Math.abs(Y)+H));if(far>.05){best={f,lines,mx:X,my:Y};heads.set(key,best);return best}}}
 best={f:.1,lines:[n.tw],mx:0,my:-.8};heads.set(key,best);return best}
const SPOTS=[];for(let i=-14;i<=14;i++)for(let j=-20;j<=20;j++)SPOTS.push([i*.04,j*.04-.02]);SPOTS.sort((a,b)=>Math.hypot(a[0]*1.6,a[1])-Math.hypot(b[0]*1.6,b[1]));
// where the name (or his eyes) goes in the arc back from n: upright, in the middle of the part that shows, and nearer the room it needs only when it
// would come too close to an edge there
const arcs=new Map();
function middle(q){let X=0,Y=0,k=0;for(let i=-60;i<=60;i++)for(let j=-60;j<=60;j++){const a=i/60,b=j/60;if(a*a+b*b<1&&Math.hypot(a-q.x,b-q.y)<q.r){X+=a;Y+=b;k++}}return[X/k,Y/k]}
function arcFit(m){const key=m.id;if(arcs.has(key))return arcs.get(key);const q=arcOf(),[cx,cy]=middle(q),mw=m.tw,two=mw.length>1?[mw.slice(0,-1),mw.slice(-1)]:[mw];let best={m:-9,v:-9};
 for(let f=.083;f>.05&&best.m<0;f-=.003)for(const lines of m.home?[two]:mw.length>1?[[mw],two,[mw.slice(0,1),mw.slice(1)]]:[two]){
  const e=m.home,w=e?.11*f/.083:Math.max(...lines.map(l=>wide(l.join(' '))))*f/2,h=e?.05*f/.083:lines.length*f*.48;
  const room=(X,Y)=>Math.min(.968-Math.hypot(Math.abs(X)+w,Math.abs(Y)+h),q.r-.012-Math.hypot(Math.abs(X-q.x)+w,Math.abs(Y-q.y)+h));
  for(let i=-20;i<=20;i++)for(let j=-20;j<=20;j++){const X=cx+i*.01,Y=cy+j*.01,k=room(X,Y),v=Math.min(k,.03)-Math.hypot(i,j)*.001;
   if(v>best.v)best={m:k,v,f,lines,e:.05*f/.083,mx:X-q.x,my:Y-q.y}}}
 arcs.set(key,best);return best}
const now=()=>({size}),at=(z,f)=>{if(!z)return f();const s=size;size=z.size;const v=f();size=s;return v}; // f as it is with the setting z
// a name's words, each at its own place from the circle's middle, in one of three roles: 'title', 'button' or 'arc'
function words(n,role,z){if(n.arc&&role==='button')role='arc';const nw=role==='button'?n.w:n.tw,two=nw.length>1?[nw.slice(0,-1),nw.slice(-1)]:[nw],{f,lines,mx,my}=at(z,()=>role==='title'?head(n,n.title||n.from?two:fit(n,two).lines):role==='arc'?arcFit(n):fit(n,two));
 const pos=[];lines.forEach((l,i)=>{const sp=wide('a a')-2*wide('a'),ws=l.map(wide),tot=ws.reduce((a,b)=>a+b,0)+sp*(l.length-1);let X=-tot/2;ws.forEach(w=>{pos.push([(X+w/2)*f,(i-(lines.length-1)/2)*f*1.16]);X+=w+sp})});
 return{f,pos,mid:[mx,my],rows:lines.length}}
// ---------- his eyes. They follow the finger (or the mouse), then keep looking at what was touched last; back on Home that is the circle you come out of. With no touch for
// LOOK.hold they wander and blink, as in the web app: look(), spots, pace and blink are lookStep(), blinkNow() and pose() of js/circle.js (Ofir 04:03: "they should follow your
// touch, basically. But if you haven't touched anything, they should start wandering around")
const HE=CIRCLE_FACE({on:()=>false}),LID=SHARED_STYLES.eyelids,LOOK={hold:6,near:1/3}; // hold: s, the app's own, which it had for a mouse only; near: closer than this they don't look all the way
const look={x:-.7,y:-.7,tx:-.7,ty:-.7,next:0,blink:0,nextBlink:2.5},gaze={x:-.7,y:-.7},touch={x:0,y:0,down:false,idle:Infinity};
const lookAt=(X,Y,down=false)=>Object.assign(touch,{x:X,y:Y,down,idle:0});
const blinkNow=()=>{const all=LID.blink_down_ms+LID.blink_up_ms,gone=(1-look.blink)*all;return look.blink<=0?0:gone<LID.blink_down_ms?gone/LID.blink_down_ms:look.blink*all/LID.blink_up_ms};
// where his eyes are on the screen n: in its middle or in its arc, or nowhere
const eyesOn=n=>{if(n.home){const h=head(n,[n.w]);return[h.mx,h.my]}if(!n.p?.home)return null;const q=arcOf(),h=arcFit(n.p);return[q.x+h.mx,q.y+h.my]};
function lookStep(dt,n,[cx,cy]){look.next-=dt;look.nextBlink-=dt;if(!touch.down&&!go)touch.idle+=dt;
 if(G.up()&&!touch.down){const q=G.target();const dx=q[0]-cx,dy=q[1]-cy,d=Math.hypot(dx,dy)||1,f=Math.min(1,d/(1/3))/d;look.tx=dx*f;look.ty=dy*f;look.next=.4}
 const to=(X,Y,near)=>{const dx=X-cx,dy=Y-cy,d=Math.hypot(dx,dy)||1,f=Math.min(1,d/near)/d;look.tx=dx*f;look.ty=dy*f};
 if(G.up()&&!touch.down);else if(touch.idle<LOOK.hold){to(touch.x,touch.y,LOOK.near);look.next=1.2}
 else if(look.next<=0){const spots=[[-.7,-.7],[.7,-.7],[0,.9],[-.9,.2],[.9,.25],[0,0]],b=n.kids.length&&Math.random()<.45?place(n.kids[Math.floor(Math.random()*n.kids.length)]):null;
  if(b)to(b.x,b.y,.001);else[look.tx,look.ty]=spots[Math.floor(Math.random()*spots.length)];look.next=1.2+Math.random()*2.4}
 const q=Math.min(1,dt*9),g=1-Math.exp(-dt*24);look.x+=(look.tx-look.x)*q;look.y+=(look.ty-look.y)*q;gaze.x+=(look.x-gaze.x)*g;gaze.y+=(look.y-gaze.y)*g;
 if(look.nextBlink<=0){look.blink=1;look.nextBlink=2.5+Math.random()*4}if(look.blink>0)look.blink=Math.max(0,look.blink-dt*1000/(LID.blink_down_ms+LID.blink_up_ms))}
function disc(o,col){x.fillStyle=col;x.beginPath();x.arc(o.x,o.y,Math.max(0,o.r),0,TAU);x.fill()}
// Every circle is a thick coin with its own rounded edge, and nothing else's: what lies on top hides the shading of what is under it, the screen's own rim included
// (Ofir 05:51: "once there is a circle above a circle, it should hide the shading from the lower circle"). So a circle's shade is laid right after its color, before anything on it
const DOME=3; // Display > Dome, as the app starts. How wide the edge is: SHARED_STYLES.dome.edge, one number for every circle
// an arc is a very big circle, so 7.5% of its own width would be nearly all of it that shows, with the highlight right through its name: its edge is as wide as that of the circles at the sides, 16 px
const rimOf=r=>r<=.75?0:r<=1.05?.1:r<=1.9?.0626:.035;
const shade=(o,col,much=1)=>{if(!DOME||much<=0)return;x.save();x.globalAlpha*=much;CIRCLE_DOME.edge(x,o.x,o.y,o.r,col,DOME,o===GLASS,0,o===GLASS?0:rimOf(o.r));x.restore()};
const coin=(o,col)=>{disc(o,col);shade(o,col)},GLASS={x:0,y:0,r:1};
function name(n,o,r0,r1,t,was){ // its name in the circle o, on the way from role r0 to role r1, or from the setting was
 if(n.toggle)return toggle(n,o);
 if(n.home){const e=q=>{const h=q==='arc'?arcFit(n):head(n,[n.w]);return[h.mx,h.my,q==='arc'?h.e:.15]},A=at(was,()=>e(r0)),B=e(r1),b=[lerp(A[0],B[0],t),lerp(A[1],B[1],t),lerp(A[2],B[2],t)];
  if(G.n===n&&(r0==='title'||r1==='title'))return him(n,o,b);if(r0==='arc'&&r1==='arc'&&G.n?.p===n&&G.hides)return; // he is out of the arc
  eyes(o.x+b[0],o.y+b[1],b[2],n.i,n.c);return}
 const seen=(r0==='title'||r1==='title')&&G.n===n?Math.min(cl(1-G.room.x*1.6),cl(1-G.u.x*4),n.low?cl(1-st.open*2):1):1; // while he speaks he stands in the name's place
 if(n.bare&&r0==='title'&&r1==='title')return;
 if(r0===r1||!n.title&&!n.bare)return put(n,o,r0,r1,t,was,seen);
 // from the words on the button to the name of the screen, which are not the same: the one goes, the other comes
 const k=r0==='button'?t:1,late=r0==='button'?cl(k*2-1):1;if(r0==='button'&&k<.5)put(n,o,'button','button',0,was,cl(1-k*2));if(late>0&&!(n.bare&&r1==='title'))put(n,r0==='button'?{x:o.x*(1-k),y:o.y*(1-k)}:o,r0==='button'?'title':r0,r1,r0==='button'?0:t,was,late*seen)}
function put(n,o,r0,r1,t,was,a){if(a<=0)return;const A=words(n,r0,was),B=words(n,r1),f=lerp(A.f,B.f,t),X=lerp(A.mid[0],B.mid[0],t),Y=lerp(A.mid[1],B.mid[1],t);x.save();x.globalAlpha*=a;x.font=FONT;x.fillStyle=n.i;x.textAlign='center';x.textBaseline='middle';
 const first=soft(t*2),then=soft(t*1.6-.6),[down,along]=B.rows<A.rows?[then,first]:[first,then];
 (r0==='button'?n.w:n.tw).forEach((w,i)=>write(w,o.x+X+lerp(A.pos[i][0]/A.f,B.pos[i][0]/B.f,along)*f,o.y+Y+lerp(A.pos[i][1]/A.f,B.pos[i][1]/B.f,down)*f,f));x.restore()}
function toggle(n,o){x.font=FONT;x.textAlign='center';x.textBaseline='middle';x.fillStyle=n.i;write(n.t,o.x,o.y-.05,.092);x.save();x.globalAlpha*=.75;write(guideOn?'On':'Off',o.x,o.y+.07,.075);x.restore()}
// a button: at rest at its place; one that lies inside is a below 1 into its fall, one at the edge has pushed in by e
function kid(k,a=1,e=1){const b=place(k);let X=b.x,Y=b.y;if(k.size){[X,Y]=fall(k.up).at(k,a);if(!puck)Y-=1.8*(1-soft(a/.3))}else if(e<1){const m=Math.hypot(b.x,b.y),d=lerp((puck?1.04:2.7)+b.r,m,soft(e))/m;X*=d;Y*=d}
 const o={x:X,y:Y,r:b.r};coin(o,k.c);name(k,o,'button','button',0)}
// the arc back on the screen n, hid of the way outside. Home has none (Ofir 03:30: "The eyes are what we need")
const GAP=.08,wait=()=>puck?GAP:3.2; // how far outside the glass an arc waits; seen from around, out of sight
const back=(n,hid=0)=>{const m=n.low||n.p;if(n.side&&hid<1)kid(n.side,1,1-hid);if(!m)return;const q=arcOf(hid*(ARC.peek+wait()));coin(q,m.c);name(m,q,'arc','arc',0)};
// a whole screen at rest, seen from o
const inside=(n,much=1)=>{disc({x:0,y:0,r:puck?1.01:1},n.c);shade(GLASS,n.c,much)}; // a hair past the glass, so that its soft edge pixels never let what is behind it through as a line
function screen(n,o,skip){x.save();x.translate(o.x,o.y);x.scale(o.r,o.r);inside(n);name(n,{x:0,y:0,r:1},'title','title',0);edge(n,1,skip);for(const k of n.kids)if(k!==skip&&k.size)kid(k);BODY[n.body]?.(n,1);over(n);x.restore()}
function edge(n,e,skip){back(n,1-soft(e));for(const k of n.kids)if(k!==skip&&!k.size)kid(k,1,e)}
// the move from A to B at z. Seen from around, the circles are drawn once more under the glass, whole, as they lie out there
function film(A,B,z){if(B.arc||B.from&&!go.out)return cover(A,B,z);if(!puck)half(A,B,z,true);x.save();x.beginPath();x.arc(0,0,puck?1.02:1,0,TAU);x.clip();half(A,B,z,false);x.restore()}
function half(A,B,z,out){const b=place(B),{a,d,k,a1,q}=line(B,z),ux=Math.cos(a),uy=Math.sin(a),R=1/Math.abs(k),mid=(1+Math.hypot(q.x,q.y)-q.r)/2,t=1-(1-z)*(1-z),far=Math.hypot(q.x,q.y);
 const edgeOf=k>0?{x:ux*(d-R),y:uy*(d-R),r:R}:{x:ux*(d+R),y:uy*(d+R),r:R},newer=out?{x:b.x*(1-z),y:b.y*(1-z),r:lerp(b.r,1,z)}:edgeOf,older=out?{x:ux*far*z,y:uy*far*z,r:lerp(1,q.r,z)}:edgeOf;
 // A: its color, its own shade, from the screen's to the arc's, its name on the way to its place in the arc, and its other circles on their way out
 const old=()=>{const o={x:ux*mid*t+(q.x-Math.cos(a1)*mid)*t,y:uy*mid*t+(q.y-Math.sin(a1)*mid)*t};if(k>0&&!out){inside(A,1-soft(z*1.5))}else{disc(older,A.c);if(!out&&z<.67)shade(GLASS,A.c,1-soft(z*1.5));shade(older,A.c,out?1:soft(-k*q.r))}
  if(out&&z>.5)return;name(A,o,'title','arc',t);if(A.body&&z<.4){x.save();x.translate(o.x,o.y);BODY[A.body]?.(A,1-z/.4);x.restore()}back(A,soft(z/PART.leave));const go=2.6*z*Math.sqrt(z);for(const j of A.kids)if(j!==B){if(j.size){x.save();x.translate(ux*go,uy*go);kid(j);x.restore()}else if(z<PART.leave)kid(j,1,1-z/PART.leave)}over(A,o)};
 // B: the same: its own edge, one look all the way, gets as big as the glass
 const fresh=()=>{if(k>0||out)disc(newer,B.c);else inside(B,0);if(newer.r<4&&(k>0||out))shade(newer,B.c,out?1:soft((k-.25)/.6));if(!out)shade(GLASS,B.c,soft((z-.3)/.5));
  name(B,{x:b.x*(1-z),y:b.y*(1-z),r:b.r},'button','title',z);for(const j of B.kids){const e=(z-(j.size?PART.drop:PART.edge))/(1-(j.size?PART.drop:PART.edge));if(e>0)kid(j,e,e)}if(B.body&&z>.6)BODY[B.body]?.(B,(z-.6)/.4);over(B)};
 const within=(o,f)=>{x.save();if(!out){x.beginPath();x.arc(o.x,o.y,o.r,0,TAU);x.clip()}f();x.restore()};
 if(k>0){old();within(newer,fresh)}else{fresh();within(older,old)}}
// a screen that a button in the arc opens, or that comes by itself: it grows from there over the old one, and what is on it comes in
function cover(A,B,z){screen(A,GLASS);if(z<=0)return;const b=place(B),g=soft(z/.62),o={x:b.x*(1-g),y:b.y*(1-g),r:lerp(b.r*(B.from==='act'||B.arc?1:.2),1.02,g)};x.save();x.beginPath();x.arc(o.x,o.y,o.r,0,TAU);x.clip();inside(B,0);const was=B.arc?B:B.from==='act'?A.low||A.side:null;if(was&&z<.3){x.save();x.globalAlpha*=1-soft(z/.3);x.fillStyle=was.c;x.fillRect(-2,-2,4,4);put(was,o,was.fixed?'button':'arc',was.fixed?'button':'arc',0,null,1);x.restore()}shade(o,B.c,1-g);shade(GLASS,B.c,g);
 const e=soft((z-.5)/.5);if(e>0){x.save();x.globalAlpha*=e;if(!B.home&&!B.bare)put(B,GLASS,'title','title',0,null,1);if(B.home)name(B,GLASS,'title','title',0);BODY[B.body]?.(B,1);x.restore();back(B,1-e);for(const k of B.kids)kid(k,e,e)}x.restore()}
// a setting changed: everything on the screen n glides from where it stood with the settings was to where it stands now
function resize(n,was,t){const mix=f=>{const a=at(was,f),b=f();return{x:lerp(a.x,b.x,t),y:lerp(a.y,b.y,t),r:lerp(a.r,b.r,t)}};inside(n);name(n,GLASS,'title','title',t,was);
 const put=(k,f,role)=>{const o=mix(f);if(k.mul&&role==='button'){const p=at(was,f),q=f(),u=Math.atan2(p.y,p.x),w=u+wrap(Math.atan2(q.y,q.x)-u)*t,d=lerp(Math.hypot(p.x,p.y),Math.hypot(q.x,q.y),t);o.x=Math.cos(w)*d;o.y=Math.sin(w)*d} /* one at the edge goes along the rim */coin(o,k.c);name(k,o,role,role,t,was)};for(const k of n.kids)put(k,()=>place(k),'button');
 back(n)}
let go=null; // {from, to, s, out, was}; out: on the way back; was: the settings before, when only those change
function paint(){const dpr=Math.min(3,window.devicePixelRatio||1),W=Math.max(1,Math.round(box.clientWidth*dpr));if(c.width!==W||c.height!==W)c.width=c.height=W;
 const R=W*(puck?.5:.27);x.setTransform(1,0,0,1,0,0);x.fillStyle=SPACE;x.fillRect(0,0,W,W);x.setTransform(R,0,0,R,W/2,W*(puck?.5:.42));
 if(intro)introDraw();else if(go?.was)resize(here,go.was,soft(go.s-1));else if(go)(go.out?film(go.to,go.from,1-go.s):film(go.from,go.to,go.s));else screen(here,GLASS);over(null);
 if(!puck){x.strokeStyle='#0F1626';x.lineWidth=.045;x.beginPath();x.arc(0,0,1.022,0,TAU);x.stroke()}}

// ---------- moving
const still=matchMedia('(prefers-reduced-motion: reduce)');let anim=null,queue=[],raf=0,last=0;
// each part of the film starts and ends gently; v is the finger's pace when it lets go, so the circle carries on from it
function runTo(to,v=0){const parts=[];for(let c=go.s;c!==to;){const n=to>c?Math.min(to,Math.floor(c+1)):Math.max(to,Math.ceil(c-1)),d=n-c,late=!!go.was,D=(late?TIME.edge:TIME.move)*Math.max(.35,Math.sqrt(Math.abs(d)));
  parts.push({c,d,D,late,v:v*d>0&&!parts.length?Math.sign(d)*Math.min(3*Math.abs(d),Math.abs(v*D)):0});c=n}
 anim={parts,t:0,to,rate:1};last=performance.now();targets();if(!raf)raf=requestAnimationFrame(frame)}
function frame(now){raf=0;if(!anim)return;const dt=Math.min(.04,Math.max(0,(now-last)/1000));last=now;
 if(queue.length)anim.rate+=(1.8-anim.rate)*Math.min(1,dt*8); // another tap waits: it hurries softly, never jumps
 let q=anim.parts[0];anim.t+=dt*anim.rate/(q?.D||1);
 if(q&&anim.t>=1){anim.t=(anim.t-1)*q.D/(anim.parts[1]?.D||1);anim.parts.shift();q=anim.parts[0]}
 if(!q||still.matches)return done();
 const t=anim.t;go.s=q.late?q.c+q.d*t:q.c+q.d*t*t*(3-2*t)+q.v*t*(1-t)*(1-t);paint();raf=requestAnimationFrame(frame)}
function done(){const was=here,go0=go;here=anim.to?go.to:go.from;go=anim=null;if(here!==was){if(here.home&&go0?.out)homeAt=performance.now();arrive()}paint();while(queue.length)if(queue.shift()())return;targets()}
// coming home, he looks at the circle you come out of
const homeward=()=>{if(go.out&&go.to.home){const b=place(go.from);lookAt(b.x,b.y)}};
const travel=(k,out)=>{if(k?.toggle)return flip();if(go||!k&&!here.p)return false;leave(out?here.p:k);go={from:here,to:out?here.p:k,s:0,out};homeward();runTo(1);return true};
// a tap during a move counts only once the screen it leads to can be seen, so a double tap doesn't go two screens
const landed=()=>!anim||go.was||(anim.to?go.s>.6:go.s<.2);

// ---------- finger
let ptr=null;
const pos=e=>{const r=box.getBoundingClientRect(),R=r.width*(puck?.5:.27);return[(e.clientX-r.left-r.width/2)/R,(e.clientY-r.top-r.height*(puck?.5:.42))/R]};
// on every other screen the bottom arc is Back: for a moment after Back has led Home, Settings takes no press there, so that one press of Back too many doesn't open it
let homeAt=-1e9;const PAUSE=800;
function hit(X,Y){let best=null,bd=.09;const t=(o,v)=>{const d=Math.hypot(X-o.x,Y-o.y)-o.r;if(d<bd){bd=d;best=v}};
 const q=arcOf();if(here.side)t(place(here.side),here.low?{out:true}:{act:true});if(here.low)t(q,{act:true});else if(here.p)t(q,{out:true});for(const k of here.kids){const b=place(k);t(b,{k})}return best?.k?.arc&&performance.now()-homeAt<PAUSE?{wait:true}:best}
// which circle a drag pulls: the one under the finger, or the one the drag brings in
function pulled(X,Y,dx,dy){const L=Math.hypot(dx,dy),u=[dx/L,dy/L],way=k=>{const b=place(k),m=Math.hypot(b.x,b.y);return m<.2?u:[-b.x/m,-b.y/m]},dot=w=>u[0]*w[0]+u[1]*w[1];
 const home=SWIPE,make=(k,w)=>({k,out:!k,w,len:k?Math.max(.7,Math.hypot(place(k).x,place(k).y)):Math.hypot(arcOf().x,arcOf().y)}),h=hit(X,Y);
 if(h?.act||h?.wait)return null;if(here.list&&!h?.out)return null;if(h&&!h.k?.toggle){const w=h.out?home:way(h.k),q=h.out?1:Math.hypot(place(h.k).x,place(h.k).y)<.2?.5:dot(w); // away from the arc it is Back, also when it starts on a button
  if(!h.out&&here.p&&dot(home)>.88&&dot(home)>q)return make(null,home);if(dot(w)>.35)return make(h.k,w)}
 let best=null,bd=.88;if(here.p&&dot(home)>bd){bd=dot(home);best=make(null,home)}
 for(const k of here.kids)if(!k.size){const w=way(k),d=dot(w);if(d>bd){bd=d;best=make(k,w)}}return best}
const tap=(X,Y)=>{if(intro){closeIntro();return true}const h=hit(X,Y);if(h?.wait)return true;if(h?.act)return here.act.hold?false:travel(here.act.to);if(h)return travel(h.k,!!h.out);return poke()};
box.addEventListener('pointerdown',e=>{if(ptr||e.button>0)return;const [X,Y]=pos(e);if(intro){closeIntro();return}ptr={id:e.pointerId,X,Y,x:X,y:Y,t:performance.now(),v:0,ok:landed()};if(!go&&here.act?.hold&&hit(X,Y)?.act){ptr.hold=true;st.held=true}try{box.setPointerCapture(e.pointerId)}catch{}});
box.addEventListener('pointermove',e=>{if(!ptr||e.pointerId!==ptr.id)return;const [X,Y]=pos(e),now=performance.now();ptr.x=X;ptr.y=Y;let d=ptr.drag;
 if(anim||ptr.hold)return;if(here.list&&!d&&(ptr.scroll||hit(ptr.X,ptr.Y)==null&&Math.abs(Y-ptr.Y)>.05)){if(ptr.scroll!=null)scroll(Y-ptr.scroll,(now-ptr.t)/1000);ptr.scroll=Y;ptr.t=now;return}
 if(!d){const dx=X-ptr.X,dy=Y-ptr.Y;if(ptr.no||Math.hypot(dx,dy)<.06)return;d=pulled(ptr.X,ptr.Y,dx,dy);if(!d){ptr.no=true;return}ptr.drag=d;d.X=X;d.Y=Y;go={from:here,to:d.out?here.p:d.k,s:0,out:d.out};leave();ptr.t=now;targets()}
 const p=cl(((X-d.X)*d.w[0]+(Y-d.Y)*d.w[1])/d.len),s=Math.min(p,.999),dt=Math.max(.004,(now-ptr.t)/1000);ptr.v=lerp(ptr.v,(s-go.s)/dt,.6);d.v=lerp(d.v||0,(p-(d.p||0))/dt,.6);ptr.t=now;go.s=s;d.p=p;paint()});
function up(e,lost){if(!ptr||e.pointerId!==ptr.id)return;const q=ptr;ptr=null;st.held=false;if(q.hold||q.scroll!=null)return;
 if(q.drag){const d=q.drag,held=performance.now()-q.t>90,flick=held?0:d.v||0,yes=!lost&&(flick>(d.out?.6:1.1)||(d.p||0)>(d.out?.25:.33)&&flick>-.5);if(yes)homeward();return runTo(yes?1:0,held?0:cl(q.v,-6,6))}
 if(lost)return;const dx=q.x-q.X,dy=q.y-q.Y,L=Math.hypot(dx,dy);
 const act=()=>L<.1?tap(q.X,q.Y):!q.no&&(d=>d?travel(d.k,d.out):false)(pulled(q.X,q.Y,dx,dy));
 if(anim){if(q.ok&&queue.length<4)queue.push(act)}else act()}
box.addEventListener('pointerup',e=>up(e));box.addEventListener('pointercancel',e=>up(e,true));
box.addEventListener('lostpointercapture',e=>up(e,true));box.addEventListener('contextmenu',e=>e.preventDefault());

// his eyes see every touch on the page, and the mouse as it moves
for(const t of['pointerdown','pointermove','pointerup','pointercancel'])addEventListener(t,e=>{if(t==='pointermove'&&e.pointerType!=='mouse'&&!touch.down)return;const down=t==='pointerdown'||t==='pointermove'&&touch.down;
 if(t==='pointerup'||t==='pointercancel'){touch.down=false;touch.idle=0}else lookAt(...pos(e),down)},true);
let eyesAt=0,seenAt=[0,0,0];
function alive(now){requestAnimationFrame(alive);const dt=Math.min(.04,Math.max(0,(now-eyesAt)/1000)),n=go?go.to:here,at0=eyesOn(n);let at=G.up()?[0,G.place()[1]]:at0;eyesAt=now;if(!at)at=[0,-.6];if(st.still)return;
 lookStep(dt,n,at);const busy=G.step(dt);if(!anim&&(busy||Math.hypot(gaze.x-seenAt[0],gaze.y-seenAt[1])>.002||look.blink!==seenAt[2])){seenAt=[gaze.x,gaze.y,look.blink];paint()}}

// real buttons under the drawing, for the keyboard and screen readers; a finger is handled above
function targets(){if(intro)return;const old=box.contains(document.activeElement);box.querySelectorAll('button').forEach(b=>b.remove());if(go)return;
 box.setAttribute('aria-label',here.name);const R=puck?50:27,cy=puck?50:42,add=(t,X,Y,r,f)=>{const b=document.createElement('button');b.type='button';b.setAttribute('aria-label',t);b.style.cssText=`left:${50+X*R}%;top:${cy+Y*R}%;width:${r*2*R}%;height:${r*2*R}%`;b.onclick=e=>{if(!e.detail&&!anim)f()};box.append(b);return b};let first=null;
 for(const k of here.kids){const b=place(k);if(k.toggle){add(k.t,b.x,b.y,b.r,()=>flip()).setAttribute('aria-pressed',guideOn);continue}const m=b.d?(1-b.d/2)/Math.hypot(b.x,b.y):1;first=add(k.t,b.x*m,b.y*m,b.d?b.d/2:b.r,()=>travel(k,false))&&first}
 const s=here.side&&{X:Math.sign(here.side.fixed.x)*.85,Y:SIDE.y};if(here.p)here.low?add(here.side.t,s.X,s.Y,.15,()=>travel(null,true)):add('Back to '+here.p.name,0,.86,.133,()=>travel(null,true));if(here.act)here.low?add(here.act.t,0,.86,.133,()=>travel(here.act.to)):add(here.act.t,s.X,s.Y,.15,()=>travel(here.act.to));if(old)box.querySelector('button')?.focus({preventScroll:true})}
