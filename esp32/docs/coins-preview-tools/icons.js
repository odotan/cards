const fs=require('fs');const s=fs.readFileSync('/mnt/project-files/phrase-to-seed/index.html','utf8');
const a=s.indexOf('function coinIcon(id) {');let d=0,i=s.indexOf('{',a);const st=a;for(;;i++){if(s[i]=='{')d++;if(s[i]=='}'&&--d==0)break}
const f=eval('('+s.slice(st,i+1)+')');const out={};
for(const id of ['btc','eth','xrp','sol','trx','doge','xlm','zec','ltc','near','atom','algo','kas','vet','dash','rune']){
 const v=f(id),vb=/viewBox="([^"]+)"/.exec(v);if(!vb){out[id]=v.replace(/<[^>]*>/g,'');continue}
 const top=/<svg[^>]*>/.exec(v)[0],w=+(/stroke-width="([\d.]+)"/.exec(top)||[0,0])[1],ops=[];
 for(const t of v.match(/<(path|circle|ellipse)[^>]*>/g)){const g=k=>(new RegExp('(?:^|\\s)'+k+'="([^"]+)"').exec(t)||[])[1],fill=/fill="currentColor"/.test(t)||/<g fill="currentColor"/.test(v)||!w;
  let dd=g('d');if(t.startsWith('<circle')){const x=+g('cx'),y=+g('cy'),r=+g('r');dd=`M${x-r} ${y}a${r} ${r} 0 1 0 ${2*r} 0a${r} ${r} 0 1 0 ${-2*r} 0Z`}
  if(t.startsWith('<ellipse')){const x=+g('cx'),y=+g('cy'),rx=+g('rx'),ry=+g('ry'),an=+(/rotate\((\d+)/.exec(t)||[0,0])[1],q=an*Math.PI/180,c=(Math.cos(q)*rx).toFixed(2),z=(Math.sin(q)*rx).toFixed(2);dd=`M${(x-c).toFixed(2)} ${(y-z).toFixed(2)}A${rx} ${ry} ${an} 1 0 ${(x+ +c).toFixed(2)} ${(y+ +z).toFixed(2)}A${rx} ${ry} ${an} 1 0 ${(x-c).toFixed(2)} ${(y-z).toFixed(2)}Z`}
  ops.push([dd,fill?0:w])}
 out[id]={vb:vb[1].split(/\s+/).map(Number),ops}}
fs.writeFileSync('icons.json',JSON.stringify(out));console.log(Object.keys(out).length,JSON.stringify(out).length,JSON.stringify(out.ltc),JSON.stringify(out.atom).slice(0,300));
