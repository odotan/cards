const H=require('./h.cjs'),h=H(360,4),o=[],s=()=>h.doc.getElementById('light').textContent,L=(t)=>{console.log((h.t||0).toFixed(1),t||'',s(),'|',h.show.now,h.show.stage)};h.t=0;const go=ms=>{h.step(ms);h.t+=ms/1000},snap=t=>{o.push(h.snap());L(t)};
const tap=(x,y)=>{h.ev('pointerdown',x,y);h.step(60);h.ev('pointerup',x,y);h.t+=.06};
go(2000);snap('open');go(4000);snap();go(3000);snap();go(3500);snap('dim');tap(60,-40);go(700);snap('tap1');tap(14,110);go(900);snap('switch');go(5000);snap();
let n=0;while(h.doc.getElementById('kept').checked&&n++<600)go(500);snap('ended');go(12000);snap('dims');go(14000);snap('off?');tap(0,0);go(800);snap('wake');tap(0,-60);go(500);snap('home');go(3000);snap();
tap(0,0);n=0;while(!/is off/.test(s())&&n++<700)go(500);snap('off by itself');h.check('once');tap(0,0);n=0;go(500);while(!/is off/.test(s())&&n++<700)go(500);snap('off, not once');
if(h.errs.length)console.log(h.errs[0].stack||h.errs[0]);H.sheet(o,6,'li.png',300);
