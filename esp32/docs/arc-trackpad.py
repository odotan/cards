# The bottom arc as a trackpad with four arrows (Ofir 2026-12-26 16:35: "like a trackpad", "maybe like a four arrow something")
import importlib.util,math
sp=importlib.util.spec_from_file_location('sf','screens-fix.py');sf=importlib.util.module_from_spec(sp);sp.loader.exec_module(sf)
from PIL import Image,ImageDraw,ImageFont
import numpy as np
R=sf.R;P=sf.P
def chev(d,u,v,a,s,k,w):
    ca,sa=math.cos(a),math.sin(a);pt=[(-s*.5,-s),(s*.5,0),(-s*.5,s)];q=[P(u+x*ca-y*sa,v+x*sa+y*ca) for x,y in pt]
    d.line(q,fill=k,width=w,joint='curve')
    for x,y in q: d.ellipse((x-w/2,y-w/2,x+w/2,y+w/2),fill=k)
def pad(im,kind,ink,bg,name):
    a=im.split()[3];b=im.convert('RGB');d=ImageDraw.Draw(b);k=sf.hx(ink);g=sf.hx(bg);soft=sf.mix(g,k,.55);c=.775
    # take the name off
    d.rectangle((*P(-.3,.73),*P(.3,.86)),fill=g)
    t=lambda v,s=.066:d.text(P(0,v),name,font=sf.f(s),fill=k,anchor='mm')
    dirs=[(1,0,0),(-1,0,math.pi),(0,-1,-math.pi/2),(0,1,math.pi/2)]
    if kind==1:
        for x,y,an in dirs: chev(d,x*.30 if x else 0,c+y*.105,an,.032,k,9)
        t(c)
    if kind==2:
        for x,y,an in dirs: chev(d,x*.10,c+y*.085-.02,an,.030,k,9)
        x,y=P(0,c-.02);r=.020*R;d.ellipse((x-r,y-r,x+r,y+r),fill=k)
    if kind==3:
        for i in range(-9,10):
            for j in range(-2,4):
                u,v=i*.062,c-.02+j*.062
                if math.hypot(u,v-1.95)<1.29 and math.hypot(u,v)<.93:
                    if abs(j)<1 and abs(u)<.03: continue
                    f=max(.12,1-math.hypot(u/.62,(v-c)/.2)*.75);x,y=P(u,v);r=.0095*R;d.ellipse((x-r,y-r,x+r,y+r),fill=sf.mix(g,k,.75*f))
        for x,y,an in dirs: chev(d,x*.085,c-.02+y*.085,an,.030,k,9)
    if kind==4:
        x,y=P(0,c-.015);r=.135*R
        d.ellipse((x-r,y-r,x+r,y+r),fill=sf.mix(g,k,.16));d.ellipse((x-r*.36,y-r*.36,x+r*.36,y+r*.36),fill=k)
        for x,y,an in dirs: chev(d,x*.095,c-.015+y*.095,an,.024,k,8)
    b.putalpha(a);return b
VI,DK='#B596F2','#26143F';LV=('#D7C8EA','#2C1C40')
pm=lambda:sf.poem(VI,DK,sf.LONG,LV,(DK,VI),(DK,VI));qr=lambda:sf.qr('above')
N=[('1  Arrows around the name',1),('2  Four arrows and a dot',2),('3  Trackpad of dots',3),('4  Round pad',4)]
D=520;o=Image.new('RGB',(4*(D+24)+24,2*(D+16)+76),(24,24,28));d=ImageDraw.Draw(o);T=ImageFont.truetype(sf.F+'SemiBold.otf',32)
for i,(n,k) in enumerate(N):
    x=24+i*(D+24);d.text((x+D/2,34),n,font=T,fill=(200,211,234),anchor='mm')
    for j,q in enumerate((pad(qr(),k,'#494612','#F0EDC2','Addresses'),pad(pm(),k,VI,DK,'Any text'))):
        q=q.resize((D,D),Image.LANCZOS);o.paste(q,(x,66+j*(D+16)),q)
o.save('/mnt/project-files/puck-firmware/previews/arc-trackpad.png',optimize=True)
