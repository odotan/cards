// random presses, checks and touches for a long while: no error, never stuck, everything returns
const H=require('./h.cjs');const seed=+process.argv[2],h=H(120,seed);let a=seed*97;const R=n=>{a=(a*48271)%2147483647;return a%n};const {w}=h,names={};
const B=[...h.doc.querySelectorAll('#acts button')],I=[...h.doc.querySelectorAll('input')];
for(let i=0;i<150;i++){const k=R(5);if(k===0)B[R(B.length)].click();else if(k===1)I[R(I.length)].click();else if(k===2){h.ev('pointerdown',R(300)-150,R(300)-150);h.step(R(700));h.ev('pointermove',R(300)-150,R(300)-150);h.step(R(300));h.ev('pointerup',0,0)}h.step(R(4000)+100)}
const ears=I.filter(i=>['headphones','earphones','earbuds'].includes(i.id)&&i.checked).length;
for(const i of I)if((i.id==='hat')!==i.checked&&(i.id==='hat'))i.click();h.step(40000);console.log(seed,'errors',h.errs.length,h.errs[0]?.stack||'','ears',ears,'now',w.eval('typeof show'));
