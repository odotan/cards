// the picture for the report: how he comes in, then all he wears, straight, tilted and shut
const H=require('./h.cjs');const o=[],h=H(700,5);h.check('headphones');h.step(5100);o.push(h.snap());
const g=(on,act,t)=>{const h=H(700,5);for(const i of h.doc.querySelectorAll('input'))if(i.checked!==on.includes(i.id))i.click();h.step(36000);h.press(act);h.step(t);o.push(h.snap());if(h.errs.length)console.log(h.errs[0].stack)};
const all=['hat','headphones','tie','brow','lash','nose','mouth'];g(all.filter(k=>k!=='hat'),'Say hello',4200);g(all,'Say hello',4200);g(all,'Hear music',2020);g(all,'Lift the hat',1700);g(all,'Hear music',1500);H.sheet(o,3,process.argv[2],480);
