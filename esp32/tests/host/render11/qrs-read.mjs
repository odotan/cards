import fs from 'fs'; const dec=(await import('/mnt/project-files/phrase-to-seed/external/paulmillr-qr-0.3.0/esm/decode.js')).default;
let ok=0,bad=0; for(const l of fs.readFileSync('/home/user/hr/shots/qr-list.txt','utf8').trim().split('\n')){ const [id,...a]=l.split(' '), t=a.join(' ');
 const b=fs.readFileSync('/home/user/hr/shots/anim-qr-'+id+'.ppm'); let p=0,n=0,v=[]; while(v.length<4){ let s=''; while(b[p]>32) s+=String.fromCharCode(b[p++]); p++; v.push(s);} const w=+v[1],h=+v[2];
 // as a phone sees it: twice the size, inverted codes turned light
 const S=+process.env.S||3,d=new Uint8ClampedArray(w*h*S*S*4); const c=b.subarray(p); const bg=c[(h*0.13|0)*w*3+w*3/2*1|0];
 const lum=(x,y)=>{const i=(y*w+x)*3; return .3*c[i]+.6*c[i+1]+.1*c[i+2];}; const inv=lum(100,110)<128;
 for(let y=0;y<h*S;y++)for(let x=0;x<w*S;x++){ const i=(y*w*S+x)*4,g=lum(x/S|0,y/S|0),q=inv?255-g:g; d[i]=d[i+1]=d[i+2]=q; d[i+3]=255; }
 let g; try{ g=dec({width:w*S,height:h*S,data:d}); }catch(e){ g='error '+e.message; } if(g===t) ok++; else { bad++; console.log(id,t,g); } }
console.log(ok,'read,',bad,'not');
