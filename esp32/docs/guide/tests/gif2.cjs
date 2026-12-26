// node gif2.cjs outdir: the opening, his first words, a circle, and how to go back
const H=require('./h.cjs'),{createCanvas}=require('/home/user/t/node_modules/@napi-rs/canvas'),fs=require('fs'),dir=process.argv[2];fs.mkdirSync(dir,{recursive:true});const Z=330,h=H(Z*2,3);h.step(50);h.press('The first screen');h.step(1700);let f=0;
const run=ms=>{for(let t=0;t<ms;t+=1000/15){h.step(1000/15);const c=createCanvas(Z,Z),x=c.getContext('2d');x.fillStyle='#C8D3EA';x.fillRect(0,0,Z,Z);x.beginPath();x.arc(Z/2,Z/2,Z/2-4,0,7);x.clip();x.drawImage(h.real,4,4,Z-8,Z-8);fs.writeFileSync(dir+'/'+String(f++).padStart(3,'0')+'.png',c.toBuffer('image/png'))}};
run(12300);h.tap(-130,40);run(12500);if(h.errs.length)console.log(h.errs[0].stack);console.log(f)
