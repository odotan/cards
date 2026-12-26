from PIL import Image,ImageDraw,ImageFont
import numpy as np,glob
D=np.array([28,40,64.]);L=np.array([200,211,234.]);BG=np.array([15,20,32.]);PINK=np.array([232,196,198.])
S=8;f=sorted(g for g in glob.glob('/usr/share/fonts/**/*.ttf',recursive=True) if 'Sans-Bold' in g)[0]
F=lambda s:ImageFont.truetype(f,s)
mix=lambda a,b,t:a+(b-a)*np.clip(t,0,1)[...,None]
W,H=280,130
ys,xs=np.mgrid[0:H*S,0:W*S]/S;X=xs-W/2;Y=ys-H+186;aa=lambda e:np.clip(e*S+.5,0,1)
def tile(arc,btn,raised):
    img=np.empty(X.shape+(3,));img[:]=BG;d=np.hypot(X,Y);img=mix(img,L if arc is L else D*1.7,aa(184-d))
    p=np.empty_like(img);p[:]=PINK;p=mix(p,arc,aa(250-np.hypot(X,Y-363)))
    y0=Y-149;r=np.hypot(X,y0);R=23.5
    lit=(X+y0)/np.maximum(r,1e-6)/1.414          # 1 = lower right
    e=.15*R*1.7;edge=np.clip(1-(R-r)/e,0,1)**1.3  # the dome's edge: 7.5% of the width, softened
    s=(-lit if raised else lit)*(edge*.9+.16*np.clip(r/R,0,1))
    base=np.broadcast_to(btn,p.shape);light=btn is L
    dk=btn*(.50 if light else .30);hi=np.array([240,244,252.]) if light else D+(L-D)*.62
    c=np.where((s<0)[...,None],mix(base,dk,-s),mix(base,hi,s))
    m=aa(R-r)[...,None];p=p*(1-m)+c*m
    m=aa(180-d)[...,None];img=img*(1-m)+p*m
    return Image.fromarray(np.clip(img,0,255).astype('uint8')).resize((W*3//2,H*3//2),Image.LANCZOS)
rows=[('Light mode','19  Light on light',L,L),('Light mode','20  Dark on light',L,D),('Dark mode','21  Dark on dark',D,D),('Dark mode','22  Light on dark',D,L)]
im=Image.new('RGB',(1100,1010),tuple(int(v) for v in BG));d=ImageDraw.Draw(im);t=tuple(int(v) for v in L)
d.text((440,28),'Pressed in',font=F(24),fill=t,anchor='mm');d.text((870,28),'Raised',font=F(24),fill=t,anchor='mm')
for i,(m,n,a,b) in enumerate(rows):
    y=60+i*237;im.paste(tile(a,b,False),(230,y));im.paste(tile(a,b,True),(660,y))
    d.text((15,y+95),n.split('  ')[0],font=F(34),fill=t,anchor='lm');d.text((68,y+85),n.split('  ')[1],font=F(17),fill=t,anchor='lm');d.text((68,y+110),m,font=F(14),fill=(140,155,185),anchor='lm')
im.save('/mnt/project-files/puck-firmware/previews/home-button-modes.png')
