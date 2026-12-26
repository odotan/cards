const {run,ev,tap,shot,T}=require('./sim.js');const ok=(n,c)=>console.log(c?'ok  ':'FAIL',n);
run(.1);ev('pointerdown',0,-.6);ev('pointerup',0,-.6);run(4);
const swipe=(x0,y0,dx,dy)=>{ev('pointerdown',x0,y0);for(let i=1;i<=10;i++){ev('pointermove',x0+dx*i/10,y0+dy*i/10);run(1/60)}ev("pointerup",x0+dx,y0+dy);run(2.6)};
const above=!!T.U;if(above){swipe(0,-.65,0,-.3);ok('swipe up on Addresses: no removed coins',T.go===0);swipe(0,-.65,0,.4);ok('swipe down brings Removed coins',T.go===1);shot('p-up');swipe(0,-.2,0,.4);ok('swipe down up there: stays',T.go===1);swipe(0,.2,0,-.4);ok('swipe up brings Addresses',T.go===0);swipe(0,-.88,0,.3);ok('from the arc down',T.go===1);swipe(0,.88,0,-.3);ok('from the arc up',T.go===0);}
shot('q-main');const c=T.all[0];tap(c.x,c.y);run(2.6);ok('address',T.view);shot('r-address');swipe(0,.3,0,-.6);ok('swipe up: next address',T.view&&T.view.to===1);swipe(0,.88,0,-.3);ok('swipe up from the arc: Addresses',!T.view);
