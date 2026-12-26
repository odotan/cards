const H=require('./h.cjs');const h=H(360,3);const out=[];for(let i=0;i<48;i++){h.step(500);out.push(h.snap())}H.sheet(out,8,'a.png');console.log(h.errs.map(e=>e.stack||e));
