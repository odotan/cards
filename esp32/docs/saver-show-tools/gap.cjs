// the clear gap between the hat and the headphones, in px of a 360 px screen, through every act: hat, headphones and eyes only
const H=require('./h.cjs');const ACTS=(process.argv[2]||'Say hello,Chat,Hear music,Look surprised,Yawn,Sneeze,Get angry,Toss the hat,Lift the hat').split(','),W=360,out=[];
for(const act of ACTS){const h=H(W,+process.argv[3]||5);for(const i of h.doc.querySelectorAll('input'))if(i.checked!==(process.argv[4]||'hat+headphones').split('+').includes(i.id))i.click();h.step(36000);let b;try{h.press(act)}catch{out.push(act+' (no button)');continue}let J=[],min=99,when=0,n=0,touch=0;
 for(let t=0;t<7000;t+=100){h.step(100);const d=h.real.getContext('2d').getImageData(0,0,W,W).data,lit=(x,y)=>d[(y*W+x)*4]>110;
  // the hat: the first lit point from the top of the middle columns, then all that joins it
  let s=-1;for(let y=8;y<W/2&&s<0;y++)for(let x=60;x<300;x++)if(Math.hypot(x-180,y-180)<172&&lit(x,y)){s=y*W+x;break}
  if(s<0)continue;const seen=new Uint8Array(W*W),q=[s],hat=[];seen[s]=1;while(q.length){const c=q.pop(),x=c%W,y=(c/W)|0;hat.push([x,y]);for(const[a,b]of[[1,0],[-1,0],[0,1],[0,-1]]){const X=x+a,Y=y+b,k=Y*W+X;if(X<0||Y<0||X>=W||Y>=W||seen[k]||Math.hypot(X-180,Y-180)>172||!lit(X,Y))continue;seen[k]=1;q.push(k)}}
  n++;if(hat.length>5200){touch++;J.push(t);if(process.argv[5])H.sheet([h.snap()],1,'joined-'+act[0]+t+'.png',360);continue}   // joined to the band
  let m=99;const set=new Set(hat.map(([x,y])=>y*W+x));for(const[x,y]of hat)for(let g=1;g<40;g++){const k=(y+g)*W+x;if(set.has(k))break;if(lit(x,y+g)){m=Math.min(m,g-1);break}}
  if(m<min){min=m;when=t}}
 out.push(act+': '+min+' px at '+when+' ms, joined '+touch+'/'+n+' '+J)}console.log(out.join('\n'));
