// node build.js "9:30 PM": the preview page from the app's own files (phrase-to-seed), nothing of him is kept here since version 15. APP=folder: another copy of them; OUT=file
const fs=require('fs'),path=require('path'),A=(process.env.APP||'/mnt/project-files/phrase-to-seed')+'/',d=__dirname;
const app=['shared/styles.js','shared/settings.js','shared/menu.js','js/circle-dome.js','js/circle-bulb.js','js/circle-face.js','js/circle-show.js'].map(f=>{const s=fs.readFileSync(A+f,'utf8');if(/<\/script/i.test(s))throw f;return'{\n'+s+'\n}'}).join('\n');
let h=fs.readFileSync(path.join(d,'page.src.html'),'utf8');for(const[k,v]of[['/*TIME*/',process.argv[2]||''],['/*APP*/',app]])h=h.split(k).join(v);
fs.writeFileSync(path.resolve(d,process.env.OUT||'../saver-show-preview.html'),h);console.log(h.length);
