import re,sys
from PIL import Image
try:
    import weasyprint
except Exception as e: print('no weasyprint',e); sys.exit()
h=open('/home/user/pub/index.html').read()
def go(w,hh,out):
    s=re.sub(r'<script.*?</script>','',h,flags=re.S); s=re.sub(r'<link[^>]*>','',s)
    s=re.sub(r'<canvas.*?</canvas>','<div id="c" class="cv"></div>',s); s=re.sub(r'<iframe.*?</iframe>','',s)
    s=s.replace('canvas,iframe{','.cv{').replace('canvas{aspect-ratio:1;','.cv{aspect-ratio:1;border-radius:50%;background:#F0EDC2;')
    s=re.sub(r'light-dark\((#\w+),#\w+\)',r'\1',s)
    s=re.sub(r'([\d.]+)d?vh',lambda m:f'{float(m[1])*hh/100}px',s); s=re.sub(r'([\d.]+)vw',lambda m:f'{float(m[1])*w/100}px',s)
    s=re.sub(r'clamp\(140px,([\d.]+)px,300px\)',lambda m:f'{min(300,max(140,float(m[1])))}px',s)
    s=re.sub(r'width:min\(100%,640px,([\d.]+)px\)',lambda m:f'width:100%;max-width:{min(640,float(m[1]))}px',s); s=re.sub(r'width:min\(100%,([\d.]+)px\)',lambda m:f'width:100%;max-width:{m[1]}px',s)
    m=re.search(r'@media\(max-width:349px\)\{(.*\})\}',s); s=s.replace(m[0],m[1].replace('canvas,iframe','.cv') if w<350 else '')
    s=s.replace('var(--at)','.4').replace('id="rim-now">','id="rim-now">10%').replace('id="ring-now">','id="ring-now">25%')
    b=lambda l,k:''.join(f'<button aria-pressed="{str(i==k).lower()}">{t}</button>' for i,t in enumerate(l))
    s=s.replace('<div id="dome">','<div id="dome">'+b(['Off','1','2×','3'],2)).replace('<div id="top">','<div id="top">'+b(['Circle','Drawer'],0))
    s=s.replace('</style>',f'@page{{size:{w}px {hh}px;margin:0}}</style>')
    weasyprint.HTML(string=s).write_pdf(out+'.pdf')
for w,hh in ((390,760),(360,640),(330,640),(844,390),(1200,700)): go(w,hh,f'out/l{w}')
