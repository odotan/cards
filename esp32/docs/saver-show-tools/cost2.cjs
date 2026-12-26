// what a frame of the show costs on 360 x 360 at 30 frames a second: node cost2.cjs seed stage. That stage and what follows, for 60 seconds
// tiles: the 20 px squares that changed (what small-area redraws send); lit: his own pixels inside them; ops: outline points the canvas was given
const H=require('./h.cjs');const h=H(360,+process.argv[2]);h.step(50);h.show.goTo(+process.argv[3]);
const g=h.real.getContext('2d');let ops=0;for(const k of ['lineTo','arc','moveTo','ellipse','quadraticCurveTo','bezierCurveTo']){const f=g[k].bind(g);g[k]=(...a)=>{ops++;return f(...a)}}
h.step(33);let prev,T=[],P=[],O=[],L=[],still=0,n=0;const N=18;
for(let i=0;i<1800;i++){ops=0;h.step(33.4);const o=ops/2,d=new Uint32Array(g.getImageData(0,0,360,360).data.buffer);if(prev){const t=new Uint8Array(N*N);let c=0,l=0;for(let p=0;p<d.length;p++){if((d[p]&255)>100)l++;if(d[p]!==prev[p]){c++;t[((p/360/20)|0)*N+((p%360)/20|0)]=1}}n++;O.push(o);L.push(l);if(!c)still++;else{T.push(t.reduce((a,b)=>a+b)*400);P.push(c)}}prev=d}
const s=(a,f)=>{a.sort((p,q)=>p-q);return [.5,.95,1].map(q=>f(a[Math.min(a.length-1,a.length*q|0)])).join(' / ')},pc=v=>(v/1296).toFixed(1)+'%';
console.log('stage '+process.argv[3],'| still',(still/n*100).toFixed(0)+'%','| changed',s(P,pc),'| 20 px tiles',s(T,pc),'| lit',s(L,pc),'| ops',s(O,v=>v|0),'| errors',h.errs.length);
