const {run,ev,tap,shot,T,els}=require('./sim.js');run(.1);ev('pointerdown',0,-.6);ev('pointerup',0,-.6);run(4);els.five.onclick();run(3);
tap(0,-.88);run(.25);shot('mm0');run(.35);shot('mm1');run(2.5);const c=T.outs()[0];tap(0,.9);run(.5);shot('mm2');run(3);const b=T.outs()[0];tap(b.x,b.y);run(2.8);tap(0,.9);run(.35);shot('mm3');
