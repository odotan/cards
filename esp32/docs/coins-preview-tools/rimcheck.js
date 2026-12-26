// The outermost ring of pixels where an arc is: its color must be the arc's own, never the screen's under it
const {run,ev,tap,shot,T,els,W,edge}=require('./sim.js');const ok=(n,c,m='')=>console.log(c?'ok  ':'FAIL',n,m);
run(.1);ev('pointerdown',0,-.6);ev('pointerup',0,-.6);run(4);
const S=W/2-6,cv=els.c,{rgb,tone,PAPER,INK,NEXT}=T.fn,px=(d,x,y)=>{const i=(y*W+x)*4;return [d[i],d[i+1],d[i+2],d[i+3]]};
// each rim pixel inside the arc against the pixels a few further in along the same line: it may only be the arc's color or its two tones
function look(name,up,own,under,shift=0){const d=cv.getContext('2d').getImageData(0,0,W,W).data,A=2.1233+shift;let worst=0,n=0;const mixes=[rgb(own),tone(rgb(own),1),tone(rgb(own),-1)],u=rgb(under);
 for(let y=0;y<W;y++)for(let x=0;x<W;x++){const X=(x+.5-W/2)/S,Y=(y+.5-W/2)/S,r=Math.hypot(X,Y);if(r<.955||r>1.004)continue;if(Math.hypot(X,Y-(up?-A:A))>1.39-3/S)continue;const q=px(d,x,y);if(q[3]<128)continue;n++;
  // how much of the way from the arc's nearest tone toward the screen's color this pixel is
  let best=9;for(let a=0;a<=1;a+=.05)for(const t of mixes.slice(1)){const m=mixes[0].map((v,i)=>v+(t[i]-v)*a),dir=u.map((v,i)=>v-m[i]),L=dir.reduce((s,v)=>s+v*v,0),off=q.slice(0,3).map((v,i)=>v-m[i]),k=Math.max(0,off.reduce((s,v,i)=>s+v*dir[i],0)/L),res=Math.hypot(...off.map((v,i)=>v-k*dir[i]))/Math.sqrt(L);best=Math.min(best,k+res)}worst=Math.max(worst,best)}
 ok(name,n>0&&worst<.1,'worst share of another color '+worst.toFixed(3)+' in '+n+' pixels');return worst}
const all=f=>{for(const k of [0,1,2]){edge('ring',[1,5,25][k]);run(.03);f(['1%','5%','25%'][k])}edge('ring',5);run(.03)};
all(k=>{look('More coins over Addresses, '+k,true,INK,PAPER);look('Your wallet, '+k,false,NEXT[0],PAPER);if(k!=='1%')shot('rim-main-'+parseInt(k))});
els.dome.kids[3].onclick();all(k=>look('More coins over Addresses at 3x, '+k,true,INK,PAPER));els.dome.kids[0].onclick();run(.03);look('dome off, top',true,INK,PAPER);look('dome off, bottom',false,NEXT[0],PAPER);els.dome.kids[2].onclick();run(.03);
tap(0,-.88);run(1.72);for(let i=0;i<4;i++){run(.06);console.log(T.ABOVEin,T.M.y,T.M.r);shot("push"+i);look("arc pushing in, frame "+i,false,PAPER,INK,(1-(t=>t*t*(3-2*t))(Math.min(1,T.ABOVEin??0)))*.2667)}run(2);all(k=>{look('Addresses under More coins, '+k,false,PAPER,INK);if(k==='25%')shot('rim-up-thick')});tap(0,.9);run(3);
for(const id of ['btc','eth','rune','xlm']){const c=T.all.find(b=>b.id===id);tap(c.x,c.y);run(2.8);all(k=>look('Addresses under '+id+', '+k,false,PAPER,c.address_fill));shot('rim-'+id);tap(0,.9);run(3)}
