// ---------- he, the guide. His eyes are the ones of Home and of the bottom arc: they come up, he gets a mouth for as long as he speaks, and his words come one by one with it
// (Ofir 2026-12-26 07:46: "once he speaks something like the instructions, such as click a button to start, then his mouth appears and I guess immediately disappears").
// He stands where the screen's name stands, so nothing he does covers a button. px of the puck's 360 circle, from its middle
const HIM={y:-112,e:20,lines:[-43,-18],f:20,word_ms:70,stay:4,nod:26};
const LINES={...SHARED_GUIDE.lines};for(const[n,t]of Object.entries(SHARED_GUIDE.tips))for(const[c,say]of Object.entries(t))LINES[n+'.'+c]={say,look:['circle','circle'],then:'circle',circle:c,stay:1.5};
const circle=(n,c)=>n.kids.find(k=>(k.menu||k.id)===c);let guideOn=!!SHARED_GUIDE.setting.default,voice=false;
const all=[],spring=(v,w,z)=>{const s={x:v,v:0,to:v,w,z};all.push(s);return s};
const G={n:null,u:spring(0,8.5,.74),room:spring(0,11,1),mw:spring(0,20,.85),mo:spring(0,42,1),mc:spring(.35,12,1),pr:spring(.45,14,.8),nod:spring(0,17,.42),rise:spring(0,6.5,.8),full:spring(0,11,1),b:null,t:0,line:null,ink:0,inkTo:0,speaking:false,hides:false,
 up:()=>G.u.to>0||G.rise.x>.02,place:()=>{const k=spot(G.n,G.line);return[0,px(HIM.y+(k?.dy||0)),px(HIM.e)]},
 // what he looks at, from the middle of the circle
 target(){const l=G.line,s=l&&LINES[l],w=!s?'you':G.speaking?s.look[G.b&&G.t>=(G.b.lines[1]??9)?1:0]:s.then,n=G.n;if(w==='circle'){const k=circle(n,s.circle);if(k){const b=place(k);return[b.x,b.y]}}if(w==='buttons'&&n?.kids.length){const ks=n.kids,i=Math.floor((G.speaking?G.t/.55:st.tm/.8))%ks.length,b=place(ks[i]);return[b.x,b.y]}if(w==='act'){const s=n?.low?null:n?.side?.fixed;return s?[s.x*.8,s.y]:[0,.95]}if(w==='back')return[0,.95];
  if(w==='page'){const q=(st.tm*.35)%1;return[lerp(-.35,.35,(q*3)%1),lerp(.15,.6,q)]}return[0,G.place()[1]+.02]},
 step(dt){if(intro){introStep(dt);return true}const sp=G.speaking;st.tm+=dt;if(sp){G.t+=dt;const w=G.b.words.filter(q=>q.at<=G.t).length;if(w!==G.seen){G.seen=w;G.nod.v+=HIM.nod}G.mo.to=SPEAK.open(G.b,G.t)}else G.mo.to=0;
  const h=1/120;for(let t=dt;t>1e-6;t-=h){const d=Math.min(h,t);for(const s of all){s.v+=((s.to-s.x)*s.w*s.w-2*s.z*s.w*s.v)*d;s.x+=s.v*d}}
  let busy=sp||st.showWave&&st.code<.99||st.held||st.open>.01;for(const s of all)if(Math.abs(s.v)<.004&&Math.abs(s.to-s.x)<.0008){s.x=s.to;s.v=0}else busy=true;
  const glide=(k,to,ms)=>{const d=dt*1000/ms;if(st[k]!==to){st[k]=st[k]<to?Math.min(to,st[k]+d):Math.max(to,st[k]-d);busy=true}};glide('code',st.codeTo,260);glide('open',st.bar&&!st.barOff?1:0,280);glide('wave',st.waveTo,500);glide('hold',(st.held||st.done)&&!go?1:0,st.held||st.done?1500:250);holding(dt);
  if(G.ink!==G.inkTo){const d=dt*1000/160;G.ink=G.ink<G.inkTo?Math.min(G.inkTo,G.ink+d):Math.max(G.inkTo,G.ink-d);busy=true}
  if(Math.abs(st.flick)>4&&!ptr){scroll(-st.flick*dt/180,0);st.flick*=Math.exp(-4*dt);busy=true}if(here.list&&G.room.x>.001)scroll(0,0);
  if(G.u.to===0&&G.u.x<.02)G.hides=false;runScene(dt);return busy}};
// Hold to sign: the bar fills for as long as it is held, and empties when it is let go. It stands at the top, because the finger is on the button
function holding(dt){if(!here.act?.hold||go)return;if(st.held&&!st.hot){st.hot=true;scene=null;if(G.up())down()}if(!st.hot)return;if(st.hold>=1){st.done=(st.done||0)+dt;st.bar={t:'Signed',at:1,mood:'good'};if(st.done>.6){st.hot=st.held=false;travel(here.act.to);return}}else st.bar={t:'Keep holding',at:st.hold,mood:'hear'};
 G.full.x=G.full.to=st.hold;G.full.v=0;st.barOff=!st.held&&!st.done&&st.hold<=0;if(st.barOff)st.hot=false}
// where the two lines fit clear of the buttons and of the rim: at 20 px if they do, else a little higher or smaller. Worked out once for a screen
const spots=new Map();
// one place for all he says on a screen, so that he doesn't move between two lines
function spot(n,id){if(!n||!id)return null;const own=n.say&&(id===n.say||id==='back'||id.startsWith(n.say+'.')),key=n.id+(own?'':id);if(spots.has(key))return spots.get(key);const says=(own?[n.say,...Object.keys(LINES).filter(k=>k.startsWith(n.say+'.')),...n.p?.home&&!n.act&&n.kids.length?['back']:[]]:[id]).map(k=>LINES[k].say),ks=[...n.kids,...n.side?[n.side]:[]].map(place);let best=null;
 for(const f of[20,19,18,17])for(const dy of[0,-4,-8,-12]){let m=9;for(const say of says)say.forEach((l,i)=>{const w=wide(l)*f/2,y=HIM.lines[i]+dy,H=f*.42;m=Math.min(m,.965*180-Math.hypot(w,Math.abs(y)+H));for(const k of ks){const X=k.x*180,Y=k.y*180;m=Math.min(m,Math.hypot(Math.max(0,Math.abs(X)-w),Math.max(0,Math.abs(Y-y)-H))-k.r*180)}});if(!best||m>best.m+.5&&best.m<6)best={f,dy,m}}
 spots.set(key,best);return best}
// his eyes, and his mouth while he has one
// the eyeballs are light and the pupils dark on every color, in Dark and in Light (Ofir 08:29: "the white eyes have white... that doesn't make sense for the eyes"). On a light ground the ball is a
// lighter tint of it, never white, with a line round it
const tints=new Map(),paleOf=c=>CIRCLE_DOME.kind(c)==='pale',EYE=c=>{if(!tints.has(c))tints.set(c,mixed(c,'#'+CIRCLE_DOME.tone(CIRCLE_DOME.hex(c),true).map(v=>Math.round(v).toString(16).padStart(2,'0')).join(''),.6));return tints.get(c)};
function eyes(X,Y,e,ink,page,mouth,mood){const l=blinkNow(),pale=paleOf(page);x.save();x.scale(1/180,1/180);HE.draw(x,X*180,Y*180,e*180,{...HE.REST,...(mood&&HE.MOODS[mood]||{}),px:gaze.x,py:gaze.y,pr:mouth?G.pr.x:HE.REST.pr,lid:l,lidR:l,rim:pale?ink:null,mw:Math.max(.02,G.mw.x),mc:G.mc.x*cl(G.mw.x/.6),mo:Math.max(0,G.mo.x)*cl(G.mw.x/.5)},{},pale?EYE(page):ink,pale?ink:page,page);x.restore();if(mouth&&G.mw.x>.05)lips(X,Y,e,ink,page)}
// his mouth, only while he speaks: a small ring that opens with every syllable (Ofir 08:16: "small o"). The app's own line under a smile was "too clear" (08:11), so it is small, thin and quiet:
// one mixed color, 60% his and 40% the screen's. Lengths in radii of his eye: at y; w and h: how wide and high, shut and what the opening adds; line: how thick
const MOUTH={y:1.72,w:[.16,.14],h:[.012,.66],line:.11,soft:.4};
function lips(X,Y,e,ink,page){const M=MOUTH,a=cl(G.mw.x/.72,0,1.1),m=Math.max(0,G.mo.x);x.save();x.translate(X,Y+M.y*e);x.scale(e,e);x.strokeStyle=mixed(ink,page,M.soft);x.lineWidth=M.line;x.beginPath();x.ellipse(0,0,(M.w[0]+M.w[1]*m)*a+.01,Math.max(M.h[0],M.h[1]*m)*a,0,0,TAU);x.stroke();x.restore()}
// base: where his eyes are on this screen when he is quiet, on Home its middle; elsewhere they are in the arc, or behind it
function him(n,o,base){const u=G.u.x,[gx,gy,ge]=G.place(),b=[base[0],base[1]+G.rise.x*1.5,base[2]],X=o.x+lerp(b[0],gx,u),Y=o.y+lerp(b[1],gy,u)+px(G.nod.x),e=lerp(b[2],ge,cl(u,0,1.1));speech(n,o);
 if(n.home)return eyes(X,Y,e,n.i,n.c,true);
 const q=arcOf(),inArc=n.p?.home;x.save();x.beginPath();x.rect(-2,-2,4,4);x.arc(q.x,q.y,q.r,0,TAU,true);x.clip();eyes(X,Y,e,n.i,n.c,true);x.restore();
 if(inArc&&Y+e>q.y-q.r){x.save();x.beginPath();x.arc(q.x,q.y,q.r,0,TAU);x.clip();eyes(X,Y,e,n.p.i,n.p.c,true);x.restore()}}
function speech(n,o){if(!G.b||G.ink<=0)return;const k=spot(n,G.line);x.save();x.globalAlpha*=G.ink;x.font=FONT;x.fillStyle=n.i;x.textAlign='left';x.textBaseline='middle';const sp=wide('a a')-2*wide('a');
 LINES[G.line].say.forEach((l,line)=>{const f=px(k.f);let X=-wide(l)*f/2;for(const w of G.b.words)if(w.line===line){if(!G.speaking||w.at<=G.t)write(w.text,o.x+X,o.y+px(HIM.lines[line]+k.dy),f);X+=(wide(w.text)+sp)*f}});x.restore()}
function over(n,o={x:0,y:0}){if(!n)return;
 if((n.body==='code'||n.low)&&G.n===n)meter(n);if(G.n!==n||n.home||G.u.x<.004&&!G.up())return;const a=n.p?.home?arcFit(n.p):null,q=arcOf();him(n,o,a?[q.x+a.mx,q.y+a.my,a.e]:[0,1.16,px(12)])}
// ---------- what happens on a screen: a list of "do this, wait", as in his show; on the puck a table
let scene=null,waitFor=0,toldBack=true; // toldBack: he has said how to go back; he says it once, on the first screen that is opened from Home
function runScene(dt){if(!scene||go)return;waitFor-=dt;for(let i=0;i<9&&scene&&waitFor<=0;i++){const r=scene.next();if(r.done){scene=null;return}waitFor=r.value}}
function* talk(id,hears,more){if(!guideOn)return;const s=LINES[id],care=s.mood==='care';G.line=id;G.b=SPEAK.beats(s.say);G.t=0;G.seen=0;const was=G.u.to;G.u.to=1;G.room.to=1;G.hides=true;G.pr.to=care?.37:.45;G.mc.to=care?-.5:.35;
 yield st.still?0:was?.05:.5;G.mw.to=.72;yield st.still?0:.16;G.ink=0;G.inkTo=1;G.speaking=true;say(id);yield G.b.end;
 G.speaking=false;if(s.mood==='glad'){G.mc.to=1;yield .7}else yield .12;G.mw.to=0; // the mouth goes at once; the words stay for a moment
 if(hears)yield* hears();else yield more?Math.min(1.5,s.stay??1.5):s.stay??HIM.stay;if(more){G.inkTo=0;yield .22;return}down();yield .3}
// all he has to say on a screen, one after another, until something is pressed: its own line, once how to go back, then each circle
function* tour(n){if(!guideOn)return;const ids=[n.say];if(n.p&&!toldBack&&!n.act&&n.kids.length){toldBack=true;ids.push('back')}for(const c in SHARED_GUIDE.tips[n.say]||{})if(circle(n,c))ids.push(n.say+'.'+c);for(let i=0;i<ids.length;i++)yield* talk(ids[i],null,i<ids.length-1)}
function down(slow=true){G.u.to=0;G.room.to=0;G.inkTo=0;G.mw.to=0;G.speaking=false;G.pr.to=.45;hush();if(!slow)G.ink=0}
function leave(to){if(to?.body==='code'&&guideOn&&!(to===listen&&st.trouble))st.code=st.codeTo=0;scene=null;if(!st.done)st.bar&&(st.barOff=true);if(G.up()||G.speaking)down();G.rise.x=G.rise.to=G.rise.v=0}
const part=(i,n)=>({t:'Part '+i+' of '+n,at:i/n,mood:'hear'}),tell=b=>{if(b){st.bar=b;if(b.at>=0)G.full.to=b.at}st.barOff=!b};
const SCENES={
 *listen(n){if(st.trouble)return yield* SCENES.trouble(n);if(guideOn){st.code=st.codeTo=0;yield .25;yield* talk('listen');st.codeTo=1}yield 4;for(const i of[1,2,3,4]){tell(part(i,4));yield .75}yield* SCENES.got(n)},
 // the phone is too quiet; then one part is missing
 *trouble(n){st.showWave=false;st.wave=st.waveTo=0;st.code=st.codeTo=1;yield 1.4;
  if(guideOn){st.showWave=true;st.codeTo=0;yield .25;yield* talk('quiet',function*(){yield 2.6;st.waveTo=1;G.pr.to=.52;yield 1.6});st.codeTo=1;yield .5}else{tell({t:'Nothing heard yet',at:-1,mood:'huh'});yield 3;tell(null);yield .4}
  tell(part(1,4));yield .8;tell(part(2,4));yield .8;tell(part(3,4));yield .9;
  if(guideOn){tell(null);st.waveTo=0;yield .5;st.codeTo=0;yield .2;yield* talk('missed');st.codeTo=1;yield .4}else{tell({t:'Play it again',at:.75,mood:'huh'});yield 2.4}
  st.showWave=false;tell(part(4,4));yield .9;yield* SCENES.got(n)},
 *got(n){tell({t:'Got it',at:1,mood:'good'});yield .9;tell(null);yield .35;travel(n.next)},
 *signed(){if(guideOn){st.code=st.codeTo=0;yield .2;yield* talk('signed')}st.codeTo=1},
};
function arrive(){const n=here;G.n=n;G.u.x=G.u.v=G.u.to=0;G.room.x=G.room.to=0;G.mw.x=G.mw.to=0;G.ink=G.inkTo=0;G.speaking=G.hides=false;G.b=G.line=null;st.scroll=st.flick=0;st.bar=null;st.open=0;G.full.x=G.full.v=G.full.to=0;st.hot=st.held=false;st.done=0;st.code=st.codeTo=guideOn&&(n===signed||n===listen&&!st.trouble)?0:1;st.showWave=false;st.hold=0;
 scene=SCENES[n.id]?SCENES[n.id](n):n.say?(function*(){yield .3;yield* tour(n)})():n.p?.home&&!toldBack?(function*(){toldBack=true;yield .3;yield* talk('back')})():null;waitFor=0;announce()}
// a tap on nothing: while he speaks he stops and goes; else, on his eyes or the screen's name, he says it again
function poke(){if(G.up()){const s=scene;down();if(here.id==='listen'||here.id==='signed'){scene=(function*(){yield .3;st.codeTo=1;if(here===listen){yield 2.5;tell(part(4,4));yield .8;yield* SCENES.got(here)}})();waitFor=0}else scene=null;return true}if(guideOn&&here.say&&!scene){arrive();return true}return false}
function flip(v=!guideOn){guideOn=v;if(!v&&G.up())down();show();paint();return true}
function jump(m){leave();go=anim=null;queue.length=0;st.trouble=m===3;here=[HOME,HOME.kids[0].kids[0],READY,listen,check][m];look.x=look.y=look.tx=look.ty=0;touch.idle=9;intro=null;toldBack=m!==0;arrive();if(m===0&&!st.still){scene=null;openIntro()}targets();paint()}
// ---------- the mumble. It is worked out here from the same rhythm; the puck can keep the short sounds ready
let ctx=null,sound=null;
function say(id){if(!voice)return;try{ctx=ctx||new(window.AudioContext||window.webkitAudioContext)();ctx.resume?.();const m=SPEAK.mumble(LINES[id].say,22050,LINES[id].mood==='care'),b=ctx.createBuffer(1,m.data.length,m.rate);b.getChannelData(0).set(m.data);sound=ctx.createBufferSource();sound.buffer=b;sound.connect(ctx.destination);sound.start()}catch{}}
function hush(){try{sound?.stop()}catch{}sound=null}
const announce=()=>{const s=here.say&&guideOn&&!intro?LINES[here.say].say.join(' '):'';document.getElementById('live').textContent=s};
