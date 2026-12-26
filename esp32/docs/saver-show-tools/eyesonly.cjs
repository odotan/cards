// only his eyes on (the puck's default, Ofir 07:05): coming in, resting, and every act he then does
const H=require('./h.cjs');const o=[],h=H(400,5);for(const i of h.doc.querySelectorAll('input'))if(i.checked!==(process.argv[3]||'').split('+').includes(i.id))i.click();
for(const t of [1000,1900,2700,1800,800,1200,1200,1200,1200]){h.step(t);o.push(h.snap())}h.step(20000);
for(const a of ['Say hello','Sneeze','Drop a marble','Yawn','Chat','Look surprised'])for(const t of [700,900,1200]){if(t===700)h.press(a);h.step(t);o.push(h.snap());if(t===1200)h.step(3500)}
if(h.errs.length)console.log(h.errs[0].stack);console.log([...h.doc.querySelectorAll('input')].map(i=>i.id+i.checked).join(' '));H.sheet(o,9,process.argv[2],210);
