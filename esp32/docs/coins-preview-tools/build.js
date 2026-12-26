const fs=require('fs');const P='/mnt/project-files/puck-firmware/docs/';const c=JSON.parse(fs.readFileSync(P+'coin-colors.json')).coins.map(({id,name,fill,ink,source})=>({id,name,fill,ink,source}));
let h=fs.readFileSync('page.src.html','utf8').replace('/*COINS*/',()=>'[\n'+c.map(o=>'  '+JSON.stringify(o)).join(',\n')+'\n]').replace('/*ICONS*/',()=>'{\n'+Object.entries(JSON.parse(fs.readFileSync('icons.json'))).map(([k,v])=>'  '+k+': '+JSON.stringify(v)).join(',\n')+'\n}');
fs.writeFileSync('test.html',h);fs.writeFileSync(P+'coins-jar-preview.html',h.replace('/*TEST*/\n',''));
