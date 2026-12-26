// ---------- the opening on the first screen. Up to the moment that the ring is the screen's edge it is the puck's own (shared/styles.js opening, 1.1.425), drawn here in short.
// New (Ofir 2026-12-26 08:11: "the circles should... do their animation, and then like be like clearly on the screen, and then go and slide grow and slide into their position...
// if you've seen them come into view as a circle, which are then pushed out to the side and kind of snap onto the sides, then you know these are circles"): the three balls grow into
// whole circles with their names, stand there for a moment, and then each one grows, slides to its side and snaps in. Then his eyes come up. Lengths are px, times seconds
const OPEN={ring:.9,drop:.7,grow:2.3,rate:[12,12.7],pull:1100,r0:74,ball:14,swell:34,split:[.65,1.25],slide:.55,from:.35,
 whole:[[-84,-38,76],[84,-38,76],[0,79,60]],come:.95,stand:1.1,go:.6,apart:.2,over:.1,snap:.42}; // whole: where each circle stands whole, x y r; come: to there; stand: how long; go: out to its side, one after another, apart; over: this much too far before it snaps back, in snap
let intro=null;
const mixed=(a,b,t)=>{const h=c=>[1,3,5].map(i=>parseInt(c.slice(i,i+2),16)),A=h(a),B=h(b);return'#'+A.map((v,i)=>Math.round(lerp(v,B[i],t)).toString(16).padStart(2,'0')).join('')};
const openIntro=()=>{intro={t:0,ring:OPEN.r0,on:false,end:0,b:[{x:0,y:-215,vx:0,vy:0,r:OPEN.ball,s:1}],from:null}};
function introStep(dt){const O=OPEN,I=intro;for(let q=dt;q>1e-6;q-=1/240){const h=Math.min(1/240,q);I.t+=h;const t=I.t,m=I.b[0],g=t-O.grow;if(I.end)continue;
  if(g<0){if(t>O.drop&&!I.on){m.vy+=O.pull*h;m.y+=m.vy*h;if(m.y>-O.r0&&m.vy>0){m.y=-O.r0;if(m.vy<70){m.vy=0;I.on=true}else m.vy*=-.28}}continue}
  if(!m.in){m.in=true;m.vx=70;m.vy=60}I.ring=O.r0+O.rate[0]*g+O.rate[1]*g*g;m.r=O.ball+O.swell*(.5-.5*Math.cos(Math.min(1,g/2.4)*TAU));
  O.split.forEach((s,i)=>{if(g>=s&&!I.b[i+1])I.b[i+1]={x:m.x,y:m.y,vx:i?-80:80,vy:-60,r:13,s:O.from,at:t}});
  for(const b of I.b){if(b.at)b.s=lerp(O.from,1,soft((t-b.at)/O.slide));b.vy+=O.pull*.45*h;b.x+=b.vx*h;b.y+=b.vy*h;const L=Math.hypot(b.x,b.y),lim=I.ring-4.5-b.r;if(L>lim&&g>.18){const ux=b.x/L,uy=b.y/L,v=b.vx*ux+b.vy*uy;b.x=ux*lim;b.y=uy*lim;if(v>0){b.vx-=1.72*v*ux;b.vy-=1.72*v*uy}}}
  for(let i=0;i<I.b.length;i++)for(let j=i+1;j<I.b.length;j++){const a=I.b[i],b=I.b[j];if(t-(b.at||0)<O.slide)continue;const dx=b.x-a.x,dy=b.y-a.y,L=Math.hypot(dx,dy)||1,o=a.r+b.r-L;if(o>0){const ux=dx/L,uy=dy/L,v=(b.vx-a.vx)*ux+(b.vy-a.vy)*uy;a.x-=ux*o/2;a.y-=uy*o/2;b.x+=ux*o/2;b.y+=uy*o/2;if(v<0){a.vx+=v*ux*.8;a.vy+=v*uy*.8;b.vx-=v*ux*.8;b.vy-=v*uy*.8}}}
  if(I.ring>=180){I.end=t;I.from=[I.b[1],I.b[2],m].map(b=>[b.x,b.y,b.r*b.s])}}
 const all=OPEN.come+OPEN.stand+OPEN.apart*2+OPEN.go+OPEN.snap;if(I.end&&I.t-I.end>=all)closeIntro()}
function closeIntro(){intro=null;arrive();if(!st.still){G.rise.x=1;G.rise.to=0;const s=scene;scene=(function*(){yield .75;yield* s||[]})()}targets()}
function introDraw(){const O=OPEN,I=intro,n=HOME;inside(n);const line=(r,a)=>{x.strokeStyle=n.i;x.lineWidth=px(9);x.lineCap='round';x.beginPath();x.arc(0,0,px(r),-TAU/4,-TAU/4+TAU*a);x.stroke()};
 if(!I.end){line(I.ring,soft(I.t/O.ring));I.b.slice().reverse().forEach(b=>{const i=I.b.indexOf(b);coin({x:px(b.x),y:px(b.y),r:px(b.r*b.s)},i?n.kids[i-1].c:n.i)});return}
 const t=I.t-I.end;if(t<.3)line(180+t*40,1);
 n.kids.map((k,i)=>i).reverse().forEach(i=>{const k=n.kids[i],F=I.from[i],W=O.whole[i],e=place(k),u=soft(t/O.come),v=(t-O.come-O.stand-i*O.apart)/O.go;let X=lerp(F[0],W[0],u),Y=lerp(F[1],W[1],u),r=lerp(F[2],W[2],u),out=0;
  if(v>0){const w=(v-1)*O.go/O.snap;out=v<1?v*v*(1.35-.35*v):w<1?1+O.over*Math.sin(Math.PI*w)*(1-w)*1.6:1;X=lerp(X,e.x*180,out);Y=lerp(Y,e.y*180,out);r=lerp(r,e.r*180,soft(v))}
  const o={x:px(X),y:px(Y),r:px(r)};coin(o,i===2?mixed(n.i,k.c,u):k.c);const f=k.arc?arcFit(k):fit(k,k.w.length>1?[k.w.slice(0,-1),k.w.slice(-1)]:[k.w]),q=cl(out),a=cl((t-.45)/.35);if(a<=0)return;
  x.save();x.globalAlpha*=a;x.font=FONT;x.fillStyle=k.i;x.textAlign='center';x.textBaseline='middle';const s=lerp(px(W[2]*.27),f.f,q);f.lines.forEach((l,j)=>write(l.join(' '),o.x+f.mx*q,o.y+f.my*q+(j-(f.lines.length-1)/2)*s*1.16,s));x.restore()})}
