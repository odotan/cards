// node strip.cjs out.png moment [ms between] [frames] [size] : one moment as a strip
const H=require('./h.cjs'),[,,out,m,ms=300,n=20,z=240]=process.argv,h=H(360),o=[];const names=['The first screen','Make a wallet','Sign a payment','It can\u2019t hear your phone'];h.step(50);h.press(names[m]);if(process.env.OFF)h.press('Off');for(let i=0;i<n;i++){h.step(+ms);o.push(h.snap())}
if(h.errs.length)console.log(h.errs[0].stack||h.errs[0]);H.sheet(o,5,out,+z);
