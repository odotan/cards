// his mouth by itself between the acts: a look every 2 s for a while
const H=require('./h.cjs');const o=[],h=H(300,+process.argv[3]||3);h.step(4000);for(let i=0;i<24;i++){h.step(2000);o.push(h.snap())}if(h.errs.length)console.log(h.errs[0].stack);H.sheet(o,8,process.argv[2]);
