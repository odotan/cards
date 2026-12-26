// frames of his waking, 25 a second, for the GIF
const H=require('./h.cjs'),fs=require('fs');fs.mkdirSync('gif',{recursive:true});const h=H(300,4);h.step(500);h.press('Wake him up');h.step(+process.argv[3]||700);const {createCanvas}=require('@napi-rs/canvas');
for(let i=0;i<+process.argv[2];i++){const o=createCanvas(312,312),x=o.getContext('2d');x.fillStyle='#C8D3EA';x.fillRect(0,0,312,312);x.drawImage(h.real,6,6);fs.writeFileSync('gif/'+String(i).padStart(3,'0')+'.png',o.toBuffer('image/png'));h.step(40)}console.log(h.show.now,h.show.stage,h.errs.length);
