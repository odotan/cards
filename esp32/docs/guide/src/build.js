// node build.js "8:10 AM": puts the parts together into ../he-guides-you.html
const fs=require('fs'),p=require('path'),d=__dirname,R=f=>fs.readFileSync(p.join(d,f),'utf8');let h=R('page.src.html');
const put={'/*TIME*/':process.argv[2]||'','/*FACE*/':R('face.js'),'/*DOME*/':R('dome.js'),'/*CODES*/':R('codes.js'),'/*LINES*/':R('guide-lines.js'),'/*SPEAK*/':R('speak.js'),'/*SCREENS*/':R('screens.js'),'/*HIM*/':R('him.js'),'/*INTRO*/':R('intro.js'),'/*MAP*/':R('map.js')};
for(const k in put)h=h.split(k).join(put[k]);fs.writeFileSync(p.join(d,'../he-guides-you.html'),h);console.log(h.length);
