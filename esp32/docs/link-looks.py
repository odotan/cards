# The link pictures with each of Jonemo's looks (Ofir 2026-12-26 16:13): his face laid on the three backgrounds of v1.1.449-link-pictures.png
src=open('/mnt/project-files/puck-firmware/docs/solid-caps.py').read()
exec(src[:src.index("o=Image.new('RGB',(1724")])
import numpy as np
HAIR=1
SH=Image.open('/mnt/project-files/phrase-to-seed-tools/previews/v1.1.449-link-pictures.png').convert('RGB')
CX,CY,R=685,315,213
yy,xx=np.mgrid[0:630,0:1200];rr=np.hypot(xx-CX,yy-CY)
def base(k):
    im=np.asarray(SH.crop((80,640*k,1280,640*k+630))).astype(float)
    inn=rr<204;dark=inn&(im.sum(2)<250)
    u,v=(xx-CX)/R,(yy-CY)/R;T=[u**a*v**b for a in range(5) for b in range(5-a)]
    A=np.stack([t[dark] for t in T],1);F=np.stack([t[inn] for t in T],1);out=im.copy();fit=im.copy()
    for c in range(3): w=np.linalg.lstsq(A,im[...,c][dark],rcond=None)[0];fit[...,c][inn]=F@w
    al=np.clip(np.nan_to_num((im-fit).sum(2)/np.maximum((np.array(L)-fit).sum(2),1)),0,1)*inn
    out[inn]=fit[inn]
    # his two waving hands, each a piece of its own in the old drawing
    m=Image.fromarray(((al>.12)*255).astype('uint8'));hands=np.zeros_like(al)
    for side,dx in((-1,-20),(1,20)):
        pts=[(x,y) for y in range(230,410) for x in (range(CX-172,CX-100) if side<0 else range(CX+172,CX+100,-1)) if m.getpixel((x,y))==255]
        ex=min(pts) if side<0 else max(pts);q=m.copy();ImageDraw.floodfill(q,ex,128);h=(np.asarray(q)==128)*al
        hands=np.maximum(hands,np.roll(h,dx,1))
    return out,hands
B=[base(k) for k in range(3)]
def look(k,h,e,hand=True):
    global EX
    EX=e;f=globals()['face'](1,1,h,False);n=f.size[0];g=(np.asarray(f.convert('RGB')).astype(float)[...,0]-D[0])/(L[0]-D[0])
    K=.84 if e>100 else .98   # smaller with the headphones, so that they stay clear of his hands
    z=round(368*K);g=Image.fromarray((np.clip(g,0,1)*255).astype('uint8')).resize((z,z),Image.LANCZOS)
    a=Image.new('L',(1200,630),0);a.paste(g,(round(CX-184*K),round(CY-184*K)));a=np.asarray(a)/255*(rr<204)
    b,hd=B[k]
    if hand: a=np.maximum(a,hd)
    return Image.fromarray(np.clip(b*(1-a[...,None])+np.array(L)*a[...,None],0,255).astype('uint8'))
