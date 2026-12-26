// his lashes with his eyes open and shut, side by side, named
const {createCanvas}=require('@napi-rs/canvas'),fs=require('fs'),H=require('./h.cjs');const o=createCanvas(1200,660),x=o.getContext('2d');x.fillStyle='#C8D3EA';x.fillRect(0,0,1200,660);
const f=H(200,5).w.CIRCLE_FACE({on:()=>true,mouth:()=>1}),I='#C8D3EA',D='#1C2840';
[['Eyes open',0],['Eyes shut',1]].forEach(([t,l],i)=>{const X=300+i*600;x.fillStyle=D;x.beginPath();x.arc(X,290,270,0,7);x.fill();f.draw(x,X,270,80,{...f.REST,lid:l,lidR:l,mc:.8,mw:.9},{lash:1,nose:1,mouth:1},I,D,D);x.fillStyle=D;x.font='600 36px Inter';x.textAlign='center';x.fillText(t,X,622)});fs.writeFileSync(process.argv[2],o.toBuffer('image/png'));
