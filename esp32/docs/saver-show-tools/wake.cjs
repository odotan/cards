// how he wakes: node wake.cjs out.png "Wake him up"|"After a short nap" [step ms] [frames]
const H=require('./h.cjs'),[,,out,b,ms=100,n=30]=process.argv,h=H(360,3),o=[];h.step(500);h.press(b);h.step(960);let t=0;for(let i=0;i<n;i++){o.push(h.snap());h.step(+ms);t+=+ms/1000;if(!h.show.waking&&!h.end){h.end=1;console.log(b,'took',t.toFixed(1),JSON.stringify(h.show.got),h.doc.getElementById('light').textContent)}}
if(h.errs.length)console.log(h.errs[0].stack||h.errs[0]);H.sheet(o,8,out,200);
