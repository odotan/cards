// presses, switches and touches at random for a long time: no errors, no number that isn't one, never stuck
const H=require('./h.cjs');let seed=+process.argv[2]||1;const R=()=>(seed=(seed*16807)%2147483647)/2147483647,h=H(90,seed),P=['brow','mouth','lash','nose','hand','tie','hat','headphones'];let same=0,was='',n=0;
for(let t=0;t<(+process.argv[3]||900);t++){const q=R();if(q<.02)h.show.goTo(Math.floor(R()*10));else if(q<.05)h.check(P[Math.floor(R()*8)]);else if(q<.06){h.ev('pointerdown',R()*200-100,R()*200-100);h.step(300);h.ev('pointerup',0,0)}
 h.step(500);{const b=h.doc.getElementById("kept");if(!b.checked)h.check("kept")}const s=h.show,k=s.stage+s.now;if(k===was)same++;else{same=0;was=k;n++}if(same>70){console.log('stuck at',k,JSON.stringify(s.got));break}
 const d=h.real.getContext('2d').getImageData(0,0,90,90).data;if(h.errs.length){console.log('ERR',k,h.errs[0].stack||h.errs[0]);break}
 const off=P.filter(p=>s.got[p]&&!h.doc.getElementById(p).checked);if(off.length&&!(off[0]==='hat'&&s.hat!=='gone')){console.log('on though switched off',off,k)}}
console.log(process.argv[2],'bits',n,'errors',h.errs.length);
