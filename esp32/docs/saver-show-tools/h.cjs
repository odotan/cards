const {JSDOM,VirtualConsole}=require('jsdom'),{createCanvas,GlobalFonts}=require('@napi-rs/canvas'),fs=require('fs');GlobalFonts.loadFontsFromDir('/usr/share/fonts/opentype/inter');
module.exports=(W=360,seed=1)=>{let now=1000,raf=[],real=createCanvas(W,W);const errs=[],vc=new VirtualConsole();vc.on('jsdomError',e=>errs.push(e.detail||e));
 const html=fs.readFileSync((process.env.PG||'/mnt/project-files/puck-firmware/docs/saver-show-preview.html'),'utf8').replace(/<link[^>]*>/,'').replace('const $=i=>','const __q=0;const $=i=>').replace('const still=','window.__show=show;const still=');let a=seed;
 const d=new JSDOM(html,{runScripts:'dangerously',virtualConsole:vc,beforeParse(w){w.Math.random=()=>{a=(a*16807+7)%2147483647;return a/2147483647};
  w.requestAnimationFrame=f=>raf.push(f);w.performance.now=()=>now;w.matchMedia=()=>({matches:false});w.devicePixelRatio=1;Object.defineProperty(w.HTMLElement.prototype,'clientWidth',{get(){return W}});
  w.HTMLElement.prototype.getBoundingClientRect=()=>({left:0,top:0,width:W,height:W});w.HTMLCanvasElement.prototype.getContext=()=>real.getContext('2d')}});
 const w=d.window,doc=w.document,step=ms=>{const e=now+ms;while(now<e-.5){now+=1000/60;const q=raf;raf=[];q.forEach(f=>f(now))}};
 return{errs,w,doc,step,real,get show(){return w.__show},press(t){[...doc.querySelectorAll('button')].find(b=>b.textContent===t).click()},check(id){doc.getElementById(id).click()},ev(t,X,Y){const e=new w.MouseEvent(t,{bubbles:true,clientX:W/2+X*W/360,clientY:W/2+Y*W/360});e.pointerId=1;doc.getElementById('c').dispatchEvent(e)},
 snap(){const o=createCanvas(W,W);o.getContext('2d').drawImage(real,0,0);return o}}};
module.exports.sheet=(cs,cols,file,z=240)=>{const r=Math.ceil(cs.length/cols),o=createCanvas(cols*z,r*z),x=o.getContext('2d');x.fillStyle='#C8D3EA';x.fillRect(0,0,cols*z,r*z);cs.forEach((c,i)=>x.drawImage(c,(i%cols)*z+3,Math.floor(i/cols)*z+3,z-6,z-6));fs.writeFileSync(file,o.toBuffer('image/png'))};
