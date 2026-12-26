const {run,ev,tap,shot,T,els,edge}=require('./sim.js');const pick=k=>els.arcs.kids?els.arcs.kids[k].onclick():els.arcs.children[k].onclick();
run(.1);ev('pointerdown',0,-.6);ev('pointerup',0,-.6);run(4);els.five.onclick();run(5);
for(const k of [0,1,2]){pick(k);run(.1);shot('q-main'+k)}
tap(0,-.88);run(.7);shot('q-move');run(5);for(const k of [0,1,2]){pick(k);run(.1);shot('q-up'+k)}
tap(0,.9);run(5);const c=T.outs().find(b=>b.id==='btc')||T.outs()[0];tap(c.x,c.y);run(3);for(const k of [0,1,2]){pick(k);run(.1);shot('q-open'+k)}
