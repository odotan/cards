const H=require('./h.cjs');const h=H(900,5);h.step(27000);h.press('Lift the hat');h.step(1600);require('fs').writeFileSync('cv.png',h.real.toBuffer('image/png'));
const html=h.doc.documentElement.outerHTML.replace(/<script[\s\S]*?<\/script>/g,'').replace(/<canvas[^>]*><\/canvas>/,'<img id="c" src="cv.png">');
// WeasyPrint keeps no checked state, light-dark() or dvh: written out here
const on=[...h.doc.querySelectorAll('input')].filter(i=>i.checked).map(i=>i.id);
for(const [W,HH,dark] of [[390,844,0],[844,390,0],[1280,800,1],[360,640,1]]){let s=html.replace(/canvas/g,'img#c').replace(/:root\{color-scheme.*?\}/,`:root{--bg:${dark?'#0F1626':'#C8D3EA'};--ink:${dark?'#C8D3EA':'#1C2840'}}`).replace(/:root\[[^{]*\{[^}]*\}/g,'').replace(/45vh/g,'0px').replace(/[^;{]*\dd?vh[^;}]*;?/g,m=>/dvh/.test(m)?'':m.replace(/([\d.]+)vh/g,(q,v)=>v*HH/100+'px')).replace(/clamp\(150px,39vw,300px\)/,Math.min(300,Math.max(150,.39*W))+'px')
 .replace(/<label><input[^>]*id="(\w+)"[^>]*>/g,(m,i)=>`<label><span class="b${on.includes(i)?' k':''}"></span>`).replace(/<input[^>]*id="(\w+)"[^>]*>/g,(m,i)=>`<span class="b${on.includes(i)?' k':''}"></span>`).replace('</style>',`.b{display:block;flex:none;width:22px;height:22px;border:2px solid var(--ink);border-radius:6px}.k{background:var(--ink)}@page{size:${W}px ${HH}px;margin:0}</style>`);
 require('fs').writeFileSync(`p${W}.html`,'<!DOCTYPE html>'+s)}
