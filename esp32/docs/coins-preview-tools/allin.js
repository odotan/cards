const {run,ev,tap,shot,T,els}=require('./sim.js');const ok=(n,c,m='')=>console.log(c?'ok  ':'FAIL',n,m);const left=()=>T.all.filter(c=>!c.out).length;
run(.1);ev('pointerdown',0,-.6);ev('pointerup',0,-.6);run(4);els.five.onclick();run(5);tap(0,-.88);run(4);ok('up',T.open);
while(left()>1){const b=T.all.find(c=>!c.out);tap(b.x,b.y);run(1.5)}ok('one left, stays',T.open&&left()===1);run(4);ok('still stays',T.open);
const b=T.all.find(c=>!c.out);tap(b.x,b.y);let t=0,gone=0,back=0,end=0,n=0;while(t<8){run(1/60);t+=1/60;if(!gone&&b.exit)gone=t;if(!back&&!T.open)back=t;if(!end&&back&&T.go===0)end=t;if(gone&&!n&&t>gone+.9){n=1;shot('a-msg')}if(back&&n===1&&t>back+.7){n=2;shot('a-back')}}
shot('a-main');ok('slides back by itself',back>0&&!T.open,'message '+(back-gone).toFixed(2)+' s, home after '+(end||t).toFixed(2)+' s');ok('all coins there',left()===0);
tap(0,-.88);run(1.7);ok('empty: goes up',T.open);run(4);ok('and comes back',!T.open);
// drag the last one down
els.five.onclick();run(4);tap(0,-.88);run(4);while(left()>1){const c=T.all.find(c=>!c.out);tap(c.x,c.y);run(1.5)}const c=T.all.find(c=>!c.out);ev('pointerdown',c.x,c.y);const f=[c.x,c.y];for(let i=1;i<=20;i++){ev('pointermove',f[0]*(1-i/20),f[1]+(.8-f[1])*i/20);run(1/60)}run(3);ok('held: waits',T.open);ev('pointerup',0,.8);run(6);ok('dropped: back',!T.open&&left()===0);
// all at once
els.five.onclick();run(4);tap(0,-.88);run(4);els.back.onclick();run(7);ok('Add all: back',!T.open&&left()===0);
els.five.onclick();run(4);tap(0,-.88);run(4);const l=T.all.filter(c=>!c.out);for(const q of l){tap(q.x,q.y);run(.05)}run(.3);tap(0,.9);run(5);ok('arc tapped before: back once',!T.open);
