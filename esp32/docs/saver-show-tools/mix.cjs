// every mix of the seven switches, at rest (still face): a sheet, and the clear room between the parts
const {createCanvas}=require('@napi-rs/canvas'),fs=require('fs'),H=require('./h.cjs');const K=['hat','headphones','tie','brow','lash','nose','mouth'],o=[],act=process.argv[3],t=+process.argv[4]||0;let bad=0;
const h=H(300,+process.argv[5]||5);h.step(36000);for(let m=0;m<128;m++){const want=K.filter((_,i)=>m>>i&1);if(act&&want.length>2&&want.length<7)continue;for(const i of h.doc.querySelectorAll('input'))if(i.checked!==want.includes(i.id))i.click();h.step(5200);if(act){h.press(act);h.step(t)}o.push(h.snap());
 // nothing of him within 4 px of the rim
 const d=h.real.getContext('2d').getImageData(0,0,300,300).data;let cut=0;for(let a=0;a<720;a++){const q=a*Math.PI/360,X=Math.round(150+Math.cos(q)*146),Y=Math.round(150+Math.sin(q)*146);if(d[(Y*300+X)*4]>120)cut++}if(cut){bad++;console.log(want.join('+'),'at the rim',cut)}}
console.log(act||'rest','mixes',o.length,'at the rim',bad,'errors',h.errs.length);H.sheet(o,act?10:16,process.argv[2],act?190:120);
