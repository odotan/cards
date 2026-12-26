// one stage's entrance and bits as a strip: node stage.cjs out.png stage [seed] [step ms] [frames]
const H=require('./h.cjs');const [,,out,i,seed=5,ms=400,n=30]=process.argv,h=H(360,+seed),o=[];h.step(50);h.show.goTo(+i);for(let k=0;k<+n;k++){h.step(+ms);o.push(h.snap())}if(h.errs.length)console.log(h.errs[0].stack||h.errs[0]);H.sheet(o,10,out,190);
