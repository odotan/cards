// The carousel on this page against the app's own code, dot for dot
const fs=require('fs'),{createCanvas}=require('@napi-rs/canvas');const {run,ev,tap,T,W}=require('./sim.js');
const A='/mnt/project-files/phrase-to-seed/',src=fs.readFileSync(A+'js/circle.js','utf8').split('\n');const a=src.findIndex(l=>l.includes('const WE = Object.assign')),b=src.findIndex(l=>l.includes('function drawWheels'));
const wheel=JSON.parse(fs.readFileSync(A+'shared/styles.js','utf8').match(/"carousel": (\{[\s\S]*?\n \})/)[1]);wheel.rows=wheel.rows||{};
const S=195,DPR=1,k=()=>1,BACK_C='#1C3340',theme=()=>null,ST={wheel},out=createCanvas(400,400),x=out.getContext('2d');
const drum=new Function('ST','DPR','k','theme','BACK_C','x',src.slice(a,b).join('\n')+';return drum')(ST,DPR,k,theme,BACK_C,x);
run(.1);ev('pointerdown',0,-.6);ev('pointerup',0,-.6);run(4);const c=T.outs()[3];tap(c.x,c.y);run(2.6);const N=T.nums;let most=0,far=0;
for(const at of [4,4.2,4.45,8.3]){x.clearRect(0,0,400,400);const items=[];for(let i=Math.max(0,Math.ceil(at-2));i<=Math.min(9,at+2);i++)if(Math.abs(i-at)*55<=80)items.push({text:String(i+1),wt:'500',px:30,deg:(i-at)*55,fit:1});drum('t',200,200,.2778*195,30*.7,false,items);
 const m=N.drum(N.numbers,at,'#1C3340'),g=m.getContext('2d').getImageData(0,0,m.width,m.height).data,h=x.getImageData(200-m.width/2,200-m.height/2,m.width,m.height).data;let d=0;for(let i=3;i<g.length;i+=4)d=Math.max(d,Math.abs(g[i]-h[i]));most=Math.max(most,d);console.log('at',at,m.width+'x'+m.height,'biggest difference',d,'of 255')}
