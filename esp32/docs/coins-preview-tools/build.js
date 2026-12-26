const fs=require('fs');const P='/mnt/project-files/puck-firmware/docs/';const c=JSON.parse(fs.readFileSync(P+'coin-colors.json')).coins.map(({choice,inverse_note,...o})=>o);
const make=f=>fs.readFileSync(f,'utf8').replace('/*COINS*/',()=>'[\n'+c.map(o=>'  '+JSON.stringify(o)).join(',\n')+'\n]').replace('/*ICONS*/',()=>'{\n'+Object.entries(JSON.parse(fs.readFileSync('icons.json'))).map(([k,v])=>'  '+k+': '+JSON.stringify(v)).join(',\n')+'\n}');
const h=make('page.src.html');
fs.writeFileSync('test.html',h);fs.writeFileSync('testd.html',make('drawer.html.src'));fs.mkdirSync('/home/user/pub',{recursive:true});
fs.writeFileSync('/home/user/pub/index.html',h.replace('/*TEST*/\n',''));fs.writeFileSync('/home/user/pub/drawer.html',make('drawer.html.src').replace('/*TEST*/\n',''));
