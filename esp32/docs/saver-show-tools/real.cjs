// he, straight from the app's own files: require('./real.cjs')({patch: s=>s, seed, light}) gives {show, x, cv, step(ms), snap()}
const fs=require('fs'),{createCanvas}=require('@napi-rs/canvas'),A='/mnt/project-files/phrase-to-seed/';
module.exports=({patch=s=>s,seed=3,W=360}={})=>{let a=seed;const w={},M=Object.create(Math);for(const k of Object.getOwnPropertyNames(Math))M[k]=Math[k];M.random=()=>{a=(a*16807+7)%2147483647;return a/2147483647};
 const run=(f,p=s=>s)=>new Function('window','globalThis','document','matchMedia','Math','performance',p(fs.readFileSync(A+f,'utf8')))(w,{window:w},{},()=>({matches:false}),M,{now:()=>0});
 for(const f of ['shared/styles.js','shared/settings.js','shared/menu.js','js/circle-bulb.js','js/circle-face.js'])run(f);run('js/circle-show.js',patch);
 const P=w.CIRCLE_SHOW({pair:['#1C2840','#C8D3EA'],day:false,fall_s:.5,times:{sleep_s:5,dim_s:10,off_s:20}}),cv=createCanvas(W,W),x=cv.getContext('2d');P.show.rest();
 return{...P,cv,x,step(ms){for(let t=0;t<ms-.5;t+=1000/60)P.show.step(1/60)},snap(){const o=createCanvas(W,W);P.show.draw(o.getContext('2d'),W);return o}}};
