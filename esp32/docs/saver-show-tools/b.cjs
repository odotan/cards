// node b.cjs out bit seconds every [checks]: a sheet of one bit
const H=require('./h.cjs');const [,,out,bit,sec,ev,...ch]=process.argv;const h=H(360,5);h.step(6000);ch.forEach(c=>h.check(c));h.step(+ch.length?6500:100);h.press(bit);const o=[];for(let t=0;t<sec*1000;t+=+ev){h.step(+ev);o.push(h.snap())}H.sheet(o,6,out,320);console.log(h.errs.map(e=>e.stack||e),o.length);
