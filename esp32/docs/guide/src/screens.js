// The few screens of the puck that this page shows, with their real names and colors (shared/menu.js and main/ui.c, Dec 26). Lengths are parts of the circle's radius; px: the puck's own pixels
const PAIR={Glacier:['#C8DDEA','#1C3340'],Burgundy:['#EAC8CF','#411A23'],Blue:['#C8D3EA','#1C2840'],Lavender:['#D7C8EA','#2C1C40'],Sage:['#DBEAC8','#31401C'],Citrus:['#F0EDC2','#494612'],Indigo:['#C8CCEA','#1C2040'],Silver:['#E3E4E5','#2E2C2E'],Starlight:['#F0E4D3','#2E3642']};
const SPACE='#727E95';
const px=v=>v/180;
// t: the words on its button; title: its own name, where that is another; bare: it shows no name; say: his line in guide-lines.js; body: what is on it; low: the bottom arc's own button, where that is not Back; side: a circle at the edge that goes on, or out
const N=(t,look,dark,o={},kids=[])=>({t,c:PAIR[look][dark],i:PAIR[look][1-dark],kids,...o});
const rim=(mul,n)=>Object.assign(n,{mul}),inn=(size,n)=>Object.assign(n,{size});
// Settings has the bottom arc of the first screen (Ofir 08:29: "if we're gonna always put a button on the bottom arc area, then we need a button on the bottom arc area, and maybe the settings should be there")
const arc=n=>Object.assign(n,{arc:true});
const PAPER={title:'Write on paper',headAt:[px(-136),.083],body:'list'};
const number=N('Next','Citrus',1,{id:'number',title:'New seed',headAt:[px(-60),.13],say:'number',body:'number',from:'act'});
// No arc is ever split in two (Ofir 2026-12-26 08:18: "we are splitting that button into two things, and I've never seen that anywhere in our app, so we actually should avoid it"):
// Back keeps the whole bottom arc and Next is a circle at the right edge; where the bottom arc is Hold to sign, the way out is a circle at the left edge
const SIDE={r:.42,peek:.3,y:-.02},pin=(t,c,i,left)=>({id:'pin '+t+c,t,c,i,kids:[],w:t.split(' '),tw:t.split(' '),name:t,...left==null?{}:{fixed:{x:(left?-1:1)*(1+SIDE.r-SIDE.peek),y:SIDE.y,r:SIDE.r,d:SIDE.peek}}});
const withNext=n=>Object.assign(n,{act:{t:'Next',to:number},side:pin('Next',number.c,number.i,false)});
const make=()=>[rim(1.05,withNext(N('Any text','Sage',0,{id:'poem',menu:'any',say:'poem',list:'poem',...PAPER,title:'Your poem'}))),rim(.88,withNext(N('Spin a seed','Burgundy',0,{id:'spin',say:'words',list:'words',...PAPER}))),rim(.76,withNext(N('Mnemonic phrase','Lavender',0,{id:'mnem',say:'words',list:'words',...PAPER})))];
const settings=id=>N('Settings','Lavender',0,{id,menu:'settings'},[inn(.33,N('Guide','Glacier',0,{id:id+'g',toggle:true})),inn(.3,N('Colors','Citrus',0,{id:id+'c'})),inn(.27,N('Screensaver','Glacier',1,{id:id+'s'})),inn(.25,N('Display','Sage',0,{id:id+'d'})),inn(.23,N('Extras','Starlight',1,{id:id+'e'})),inn(.2,N('Sound','Burgundy',0,{id:id+'o'}))]);
const HOME=N('Home','Blue',1,{id:'home',home:true,say:'home'},[
 rim(1.14,N('Create a wallet','Glacier',0,{id:'create',say:'create'},[rim(1.05,N('On this puck','Citrus',1,{id:'on_puck',say:'on_puck'},make())),rim(.88,N('On my phone','Lavender',1,{id:'on_phone',say:'on_phone'},[rim(1.05,N('Seed by sound','Sage',0,{id:'sound1',menu:'sound'})),rim(.88,N('Type the words','Burgundy',0,{id:'type1',menu:'type'}))]))])),
 rim(1.14,N('I have a wallet','Burgundy',0,{id:'have',say:'have'},[rim(1.05,N('Type my text','Sage',1,{id:'type2',menu:'type_text'})),rim(.88,N('Type my words','Glacier',1,{id:'type3',menu:'type_words'})),rim(.76,N('Seed by sound','Citrus',1,{id:'sound2',menu:'sound'}))])),
 arc(settings('set1'))]);
const signed=N('Hold to sign','Blue',0,{id:'signed',bare:true,say:'signed',body:'code',code:'signed',from:'act'});
const check=N('Check','Citrus',1,{id:'check',title:'Check before you sign',headAt:[px(-104),.111],say:'check',body:'pay',from:'auto',act:{t:'Hold to sign',hold:true,to:signed},low:pin('Hold to sign',PAIR.Citrus[0],PAIR.Citrus[1]),side:pin('Don\u2019t sign',PAIR.Glacier[0],PAIR.Glacier[1],true)});
const listen=N('Listen','Blue',0,{id:'listen',bare:true,say:'listen',body:'code',code:'lock',next:check});
const READY=N('Sign a payment','Glacier',0,{id:'ready',menu:'sign',title:'Ready to sign',say:'ready'},[inn(.33,listen)]);
const HOME2=N('Home','Blue',1,{id:'home2',home:true,say:'go_on',from:'act'},[rim(1.08,READY),rim(.94,N('Addresses','Citrus',0,{id:'addr',menu:'addresses'})),rim(.84,N('Watch key','Sage',0,{id:'watch',menu:'watch_key'})),arc(settings('set2'))]);
number.act={t:'Next',to:HOME2};number.side=pin('Next',HOME2.i,HOME2.c,false);
(function link(n){n.w=n.t.split(' ');n.name=n.title||n.t;n.tw=n.name.split(' ');n.kids.forEach(k=>{k.p=k.up=n;link(k)})})(HOME);
(function link(n){n.w=n.t.split(' ');n.name=n.title||n.t;n.tw=n.name.split(' ');n.kids.forEach(k=>{k.p=k.up=n;link(k)})})(HOME2);
for(const [n,p] of [[number,HOME.kids[0].kids[0]],[check,READY],[signed,READY]]){n.p=n.up=p;n.w=n.t.split(' ');n.name=n.title||n.t;n.tw=n.name.split(' ')}
// Dark is as it is; Light swaps the two colors of every circle and of the screen it opens into, so that a circle still grows into its own color (Ofir 08:23: "we should have a dark mode and
// a light mode, and they should just be the inverses of each other"). The two screens with a code to scan stay dark on light in both, because many cameras can't read a light code on dark
let light=false;const EVERY=new Set();(function all(n){if(!n||EVERY.has(n))return;EVERY.add(n);[...n.kids,n.low,n.side,n.act?.to,n.next].forEach(all)})(HOME);[HOME2].forEach(function all(n){if(!n||EVERY.has(n))return;EVERY.add(n);[...n.kids,n.low,n.side,n.act?.to,n.next].forEach(all)});
const setLight=v=>{if(v!==light){light=v;for(const n of EVERY)if(n.body!=='code')[n.c,n.i]=[n.i,n.c]}};
// ---------- what is on them. The words and the address are the usual public samples, no one's own
const LISTS={words:{row:40,f:27,num:true,rows:'legal winner thank year wave sausage worth useful legal winner thank yellow'.split(' ')},
 poem:{row:25,f:17.5,rows:['At home Jacob harnesses','cracked yellow rats','','And next he labels','cool studded hats','','He points at bushy','dark bins','','And later he hugs','obedient smiling twins']}};
const st={room:0,scroll:0,flick:0,code:1,codeTo:1,wave:0,waveTo:0,tm:0,hold:0,held:false,bar:null,open:0,still:false};
const reach=L=>L.rows.length*L.row,TOP=()=>lerp(-112,2,cl(G.room.x)),BOTTOM=124;
function scroll(dy,dt){const L=LISTS[here.list],lim=Math.max(0,reach(L)-(BOTTOM-TOP())+16),was=st.scroll;st.scroll=cl(st.scroll-dy*180,0,lim);st.flick=dt>0?(st.scroll-was)/dt:0}
const txt=(w,X,Y,f,al='center')=>{x.textAlign=al;write(w,px(X),px(Y),px(f))};
const CODE=k=>{const [n,s]=SAMPLE_CODES[k];return CODE[k]||(CODE[k]={n,rows:s.split(' ').map(r=>{let v=0n;for(const c of r)v=v*36n+BigInt(parseInt(c,36));return v.toString(2).slice(1)})})};
// the address on 3 rows (Ofir 08:36: "Definitely 3 rows"), in the normal letters (08:38: "I do like the proportionally like spaced letter types"). The rows are cut where their lengths come out most
// alike, not where the letters are equally many. Then they are centered as they are, or stretched: the shorter ones get a little more room between the letters until all are equally long.
// The three are the usual public samples: 42 letters, 34 and 62. Of the numbers: quiet, and while he speaks; the letters are as big as the longest row lets them be, up to f
const ADDRESSES={42:'bc1qw508d6qejxtdg4y5r3zarvary0c5xw7kv8f3t4',34:'3P14159f73E4gFr7JterCCQh9QjiTjiZrG',62:'bc1qrp33g0q5c5txsp9arysrx4k6zdkfs4nce4xj0gdcccefvpysxf3qccfmv3'},PAY={pay:-73,sum:[-49,13],to:-23,rows:[[3,27],[41,22]],f:[23,19],room:[222,222],fee:[87,108]};
let long=42;const same=true; /* Ofir 08:40: "Same length" */const cuts=new Map(),widthOf=l=>wide(l);
function inRows(s){if(cuts.has(s))return cuts.get(s);const n=s.length,m=Math.round(n/3);let best=null;for(let i=m-3;i<=m+3;i++)for(let j=2*m-4;j<=2*m+4;j++){if(j<=i||j>=n)continue;const r=[s.slice(0,i),s.slice(i,j),s.slice(j)],w=r.map(widthOf),off=Math.max(...w)-Math.min(...w);if(!best||off<best.off-1e-6)best={off,r,w,max:Math.max(...w)}}cuts.set(s,best);return best}
function address(X0,Y0,dy,f){const {r,w,max}=inRows(ADDRESSES[long]);x.save();x.font=FONT;x.textAlign='left';r.forEach((l,k)=>{const Y=px(Y0+k*dy),F=px(f);if(!same){x.textAlign='center';write(l,px(X0),Y,F);return}const gap=(max-w[k])/(l.length-1);let X=px(X0)-max*F/2;for(let i=0;i<l.length;i++){write(l[i],X+(wide(l.slice(0,i+1))-wide(l[i]))*F+gap*i*F,Y,F)}});x.restore()}
const BODY={
 list(n){const L=LISTS[n.list],top=TOP();x.save();x.font=FONT;x.textBaseline='middle';x.fillStyle=n.i;const a0=x.globalAlpha;
  L.rows.forEach((w,i)=>{const y=top+L.row/2+4+i*L.row-st.scroll;if(!w||y<top-8||y>BOTTOM+6)return;const a=cl(Math.min((y-top+2)/(L.row*.45),(BOTTOM+8-y)/(L.row*.5)));if(a<=0)return;x.globalAlpha=a0*a;
   if(L.num){x.save();x.globalAlpha*=.65;txt(String(i+1),-52,y+2,16,'right');x.restore();txt(w,-38,y,L.f,'left')}else txt(w,0,y,L.f)});x.restore()},
 number(n){x.font=FONT;x.textBaseline='middle';x.fillStyle=n.i;txt('73C5DA0A',0,lerp(2,40,G.room.x),40)},
 pay(n){const q=cl(G.room.x),a0=x.globalAlpha;x.font=FONT;x.textBaseline='middle';x.fillStyle=n.i;const row=(w,y0,y1,f,a=1)=>{x.globalAlpha=a0*a;txt(w,0,lerp(y0,y1,q),f)};
  // the whole address on two lines, as everywhere else, with no gaps in it (Ofir 08:19: "Bitcoin address is split into... batches of 4. I don't like that")
  const P=PAY,[A,B]=P.rows,m=inRows(ADDRESSES[long]).max,big=i=>Math.min(P.f[i],P.room[i]/m);row('Pay',P.pay,-20,14,.75*cl(1-q*2));row('0.01234567 BTC',...P.sum,24);row('To',P.to,18,14,.75*cl(1-q*2));x.globalAlpha=a0;address(0,lerp(A[0],B[0],q),lerp(A[1],B[1],q),lerp(big(0),big(1),q));row('Network fee 0.000014 BTC',...P.fee,12.5,.75);x.globalAlpha=a0},
 code(n){if(st.code>.01){const {n:m,rows}=CODE(n.code),t=x.getTransform(),cell=Math.max(1,Math.floor(px(200)*t.a/m)),X=Math.round(t.e-cell*m/2),Y=Math.round(t.f+px(30)*t.a-cell*m/2);x.save();x.globalAlpha*=st.code;x.setTransform(1,0,0,1,0,0);x.fillStyle=n.i;rows.forEach((r,y)=>{for(let a=0;a<m;a++)if(r[a]==='1'){let b=a;while(b<m&&r[b]==='1')b++;x.fillRect(X+a*cell,Y+y*cell,(b-a)*cell,cell);a=b}});x.restore()}
  // what the microphone hears, in place of the code while he speaks of it
  const w=1-st.code;if(n.code==='lock'&&w>.05&&st.showWave){x.save();x.globalAlpha*=w*.8;x.strokeStyle=n.i;x.lineWidth=px(3);x.lineCap=x.lineJoin='round';x.beginPath();for(let i=0;i<=48;i++){const q=i/24-1,e=1-q*q,y=e*st.wave*(18*Math.sin(st.tm*17+i*.9)+13*Math.sin(st.tm*29+i*1.7));x[i?'lineTo':'moveTo'](px(q*92),px(52+y))}x.stroke();x.restore()}},
};
// How far it is: the app's own bar, the one under a phrase while it is still too short (index.html #a_meterBar, #a_meterFill, #a_meterText): 8 high, round ends, the empty part 18% of the
// ink, the words 13 px under it. The same one in the same place while it listens and while Hold to sign is held, his eyes over it (Ofir 08:18: "Let's have the same progress bar as we have
// for the rest of the app, such as we did in the entropy progress bar"). bar: {t, at: 0 to 1, or -1 for words with no bar, mood}
const METER={y:-112,w:150,h:8,track:.18,gap:5,f:13,eyes:-139,e:11};
function meter(n){const b=st.bar,o=soft(st.open)*cl(1-G.u.x*3);if(!b||o<.02)return;const M=METER,q=b.at<0?0:G.full.x,line=(w,a)=>{x.save();x.globalAlpha*=a;x.beginPath();x.roundRect(px(-M.w/2),px(M.y-M.h/2),px(w),px(M.h),px(M.h/2));x.fillStyle=n.i;x.fill();x.restore()};
 x.save();x.globalAlpha*=o;if(b.at>=0){line(M.w,M.track);if(q>.004){x.save();x.beginPath();x.roundRect(px(-M.w/2),px(M.y-M.h/2),px(M.w),px(M.h),px(M.h/2));x.clip();line(Math.max(M.h,M.w*q),1);x.restore()}}
 x.font=FONT;x.textBaseline='middle';x.fillStyle=n.i;txt(b.t,0,b.at<0?M.y+4:M.y+M.h/2+M.gap+M.f*.55,b.at<0?15:M.f);x.restore();eyes(0,px(M.eyes),px(M.e)*o,n.i,n.c,false,b.mood)}
