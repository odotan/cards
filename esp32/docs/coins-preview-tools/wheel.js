const {run,ev,tap,shot,T,els,W,edge}=require('./sim.js');const ok=(n,c,m='')=>console.log(c?'ok  ':'FAIL',n,m);
run(.1);ev('pointerdown',0,-.6);ev('pointerup',0,-.6);run(4);
const N=T.nums,num=()=>N.numbers.get(),coin=()=>T.view.b.id,ST=50/195;
const pull=(a,b,c,d,s=.4,hold=.2)=>{ev('pointerdown',a,b);const n=Math.round(s*60);for(let i=1;i<=n;i++){ev('pointermove',a+(c-a)*i/n,b+(d-b)*i/n);run(1/60)}if(hold)run(hold),ev('pointermove',c,d);ev('pointerup',c,d);run(1.2)};
const open=id=>{const c=T.all.find(b=>b.id===id);tap(c.x,c.y);run(2.6)},Y=.611,L=-.82,l=T.outs().map(b=>b.id);console.log(l.join(' '));
open('eth');const i=l.indexOf('eth');ok('open',coin()==='eth'&&num()===0);shot('k-eth');
pull(.1,Y,.1-ST*2,Y);ok('numbers: two on',num()===2&&coin()==='eth',num());pull(0,Y,ST,Y);ok('one back',num()===1,num());tap(.23,Y);run(1);ok('tap the next number',num()===2);tap(-.23,Y);run(1);ok('tap the one before',num()===1);
pull(.1,L,.1-ST,L);ok('logos: next coin',coin()===l[i+1],coin());ok('it starts on its own first address',num()===0);pull(0,.3,0,-.2,.2,0);ok('swipe on the code: next address',num()===1,num());pull(0,.1,0,.6,.2,0);ok('and back',num()===0,num());
pull(0,L,ST,L);ok('back to the coin before, on the address it was left on',coin()==='eth'&&num()===1,coin()+num());tap(.23,L);run(1);ok('tap the next logo',coin()===l[i+1]);tap(-.23,L);run(1);ok('tap the one before',coin()==='eth');
pull(0,L,-ST*9,L,.8);ok('far along',l.indexOf(coin())===i+9,coin());pull(0,L,ST*30,L,.8);ok('stops at the first',coin()===l[0],coin());pull(0,L,ST,L);ok('and stays',coin()===l[0]);
ev('pointerdown',0,L);for(let k=1;k<=10;k++){ev('pointermove',-ST*.45*k/10,L);run(1/60)}shot('k-turn');ev('pointermove',-ST*.55,L);run(1/60);shot('k-turn2');ev('pointerup',-ST*.55,L);run(1);
ev('pointerdown',0,Y);for(let k=1;k<=10;k++){ev('pointermove',-ST*.4*k/10,Y);run(1/60)}shot('k-num');ev('pointerup',-ST*.4,Y);run(1);
pull(0,Y,.05,Y-.4,.3);ok('up from the numbers: nothing',!!T.view);
els.five.onclick();run(.5);ok('five fewer logos',N.coins.count()===11&&!!T.view,N.coins.count());
for(let k=0;k<3;k++){els.five.onclick();run(.5)}ok('one coin left',N.coins.count()===1,N.coins.count());pull(0,L,-ST*2,L);ok('stands still',N.coins.get()===0&&N.coins.off===0);shot('k-one');els.back.onclick();run(1);
tap(0,.9);run(3);ok('back by the arc',!T.view&&!T.open);open('btc');pull(0,.88,0,.5);run(2);ok('back by a swipe from the arc',!T.view);
for(const b of T.all){const q=N.lines(N.LONG[b.id]);console.log(b.id,N.LONG[b.id],'letters',q.ys.length,'line'+(q.ys.length>1?'s':''),(q.size*180).toFixed(1)+' px on the puck')}
for(const id of l){open(id);shot('k-'+id);tap(0,.9);run(3)}
