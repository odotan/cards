import numpy as np, math
from PIL import Image, ImageDraw, ImageFont
S=2; NAVY=np.array([0x1C,0x28,0x40],float); LIGHT=np.array([0xC8,0xD3,0xEA],float)
W,H,R,G=560,360,118,14
AA=2
yy,xx=np.mgrid[0:H*AA,0:W*AA]; xx=(xx+.5)/AA; yy=(yy+.5)/AA
def frame(b,look=(-.27,-.27)):
    """b 0..1: how far each visor has turned from the back of its hinge to the front middle"""
    img=np.zeros((H*AA,W*AA,3))+NAVY
    b=b*math.pi/2
    for e in (-1,1):
        cx=W/2+e*(R+G/2); u=(xx-cx)/R; v=(yy-H/2)/R; rr=u*u+v*v; m=rr<=1
        z=np.sqrt(np.clip(1-rr,0,1))
        img[m]=LIGHT
        img[((u-look[0])**2+(v-look[1])**2<=(7/15)**2)&m]=NAVY
        a=np.arctan2(z,np.abs(v))           # 0 at the top or bottom edge, 90 degrees at the front middle
        lid=m&(a<b+1e-6)&(b>.01)
        sh=(.10+.22*z)[...,None]
        img=np.where(lid[...,None],NAVY+(LIGHT-NAVY)*sh,img)
        ed=(np.abs(a-b)*np.maximum(np.sqrt(z*z+v*v),.02)<.022)&m&(b>.03)
        img[ed]=NAVY+(LIGHT-NAVY)*.62
        ring=(np.abs(np.sqrt(rr)-1)<.016)
        k=min(1,b/.5); img[ring]=NAVY+(LIGHT-NAVY)*(.62)
    im=Image.fromarray(img.clip(0,255).astype('uint8')).resize((W,H),Image.LANCZOS); return im
ease=lambda t:t*t*(3-2*t)
fr=[];d=[]
def add(b,ms): fr.append(frame(b)); d.append(ms)
add(0,900)
for i in range(1,5): add(ease(i/4),40)
add(1,60)
for i in range(4,-1,-1): add(ease(i/5),40)
add(0,1000)
for i in range(1,26): add(ease(i/25),60)
add(1,1300)
for i in range(6,-1,-1): add(ease(i/7),40)
P='/mnt/project-files/puck-firmware/previews/'
q=[f.quantize(64,dither=0) for f in fr]
q[0].save(P+'eyelid-two-visors.gif',save_all=True,append_images=q[1:],duration=d,loop=0,optimize=False)
st=[0,.35,.65,.88,1]; sh=Image.new('RGB',(W//2*5,H//2),tuple(int(c) for c in NAVY))
for i,b in enumerate(st): sh.paste(frame(b).resize((W//2,H//2),Image.LANCZOS),(i*W//2,0))
sh.save(P+'eyelid-two-visors-steps.png'); print(len(fr))
