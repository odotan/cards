// node rows.cjs out.png: Check with the address on 2, 3 and 4 rows, quiet, and while he speaks
const H=require('./h.cjs'),{createCanvas}=require('/home/user/t/node_modules/@napi-rs/canvas'),fs=require('fs'),h=H(480,5),T=h.t,z=420,L=50,c=createCanvas(3*z,2*z+L),x=c.getContext('2d');x.fillStyle='#8E9AB3';x.fillRect(0,0,c.width,c.height);h.step(50);
[2,3,4].forEach((n,i)=>{const put=r=>{x.save();x.beginPath();x.arc((i+.5)*z,r*z+L+z/2,z/2-8,0,7);x.clip();x.drawImage(h.snap(),i*z+8,r*z+L+8,z-16,z-16);x.restore()};x.fillStyle='#1C2840';x.font='600 28px Inter';x.textAlign='center';x.fillText(n+' rows',(i+.5)*z,36);
 h.press('Off');h.press(String(n));h.step(900);put(0);h.press('On');h.step(3300);put(1)});
if(h.errs.length)console.log(h.errs[0].stack||h.errs[0]);fs.writeFileSync(process.argv[2],c.toBuffer('image/png'));
