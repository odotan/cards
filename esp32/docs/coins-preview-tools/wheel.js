const {run,ev,tap,shot,T,els,W}=require('./sim.js');const ok=(n,c,m='')=>console.log(c?'ok  ':'FAIL',n,m);
run(.1);ev('pointerdown',0,-.6);ev('pointerup',0,-.6);run(4);
const at=(k,n)=>{els.wheel.kids[k].onclick();run(.05)},pull=(a,b,c,d,s=.4,hold=.2)=>{ev('pointerdown',a,b);const n=Math.round(s*60);for(let i=1;i<=n;i++){ev('pointermove',a+(c-a)*i/n,b+(d-b)*i/n);run(1/60)}if(hold)run(hold),ev('pointermove',c,d);ev('pointerup',c,d);run(1.5)};
const open=id=>{const c=T.all.find(b=>b.id===id);tap(c.x,c.y);run(2.6)};
open(process.argv[3]||'btc');ok('address',T.view&&T.view.p===0);
const go=n=>{T.view.to=n;run(2)};
go(4);for(const k of [0,1,2,3]){at(k);shot('w'+k)}
at(0);const v=()=>T.view&&T.view.p;
pull(.68,-.1,.68,-.1-.2667);ok('right: one number under the finger is one address',v()===5,v());
pull(.68,-.1,.68,-.1-.2667*3);ok('right: three',v()===8,v());pull(.68,-.4,.68,-.4+.2667*2);ok('right: back two',v()===6,v());
tap(.68,-.18+.22);run(1.5);ok('tap the next number',v()===7,v());tap(.68,-.18-.22);run(1.5);ok('tap the one before',v()===6,v());tap(.68,-.18);run(1);ok('tap the front one: stays',v()===6,v());
pull(0,.2,0,-.4,.2,0);ok('swipe up the page: next',v()===7,v());pull(0,-.3,0,.3,.2,0);ok('swipe down: before',v()===6,v());
at(1);pull(-.68,-.1,-.68,-.37);ok('left',v()===7,v());at(2);pull(.68,-.1,.68,-.37);ok('both, by the right',v()===8,v());pull(-.68,-.4,-.68,-.13);ok('both, by the left',v()===7,v());
at(3);pull(.1,.64,.1-.2667,.64);ok('bottom: sideways',v()===8&&T.view.across,v());pull(0,.64,.2667*2,.64);ok('bottom: back two',v()===6,v());tap(.22,.64);run(1.5);ok('bottom: tap the next',v()===7,v());pull(0,.6,0,0,.2,0);ok('bottom: swipe up from it: next',v()===8&&!T.view.across,v());
ev('pointerdown',0,.64);for(let i=1;i<=10;i++){ev('pointermove',-.012*i,.64);run(1/60)}shot('w-turn3');ev('pointerup',-.12,.64);run(1);
at(0);ev('pointerdown',.68,-.1);for(let i=1;i<=10;i++){ev('pointermove',.68,-.1+.012*i);run(1/60)}shot('w-turn0');ev('pointerup',.68,.02);run(1);
pull(.68,0,.68,-.45,.1,0);ok('a flick runs on',v()===9,v());shot('w-last');
tap(0,.9);run(3);ok('back by the arc',!T.view);open('eth');pull(0,.88,0,.5);run(1);ok('back by a swipe from the arc',!T.view);
