from PIL import Image,ImageDraw,ImageFont
import numpy as np,glob,math
D=np.array([28,40,64.]);L=np.array([200,211,234.]);BG=np.array([15,20,32.])
S=8
f=sorted(g for g in glob.glob('/usr/share/fonts/**/*.ttf',recursive=True) if 'Sans-Bold' in g)[0]
mix=lambda a,b,t:a+(b-a)*np.clip(t,0,1)[...,None]
def tile(k):
    W,H=280,150;ys,xs=np.mgrid[0:H*S,0:W*S]/S
    X=xs-W/2;Y=ys-H+186        # puck centre at Y=0
    img=np.empty(X.shape+(3,));img[:]=BG
    d=np.hypot(X,Y);aa=lambda e:np.clip(e*S+.5,0,1)
    img=mix(img,L,aa(184-d));inn=aa(180-d);p=np.empty_like(img);p[:]=D
    a=np.hypot(X,Y-363);p=mix(p,L,aa(250-a))
    y0=Y-149;r=np.hypot(X,y0);R=23.5;q=np.clip(r/R,0,1)
    lit=(X+y0)/(R*1.414)       # -1 upper left, 1 lower right
    def ring(p,R,w,c): return mix(p,c,aa(w/2-abs(r-R)))
    def hollow(p,R,base,dark,light,deep=1):
        s=np.clip(lit*23.5/R,-1,1)*np.clip(r/R,0,1)**.8*deep
        c=np.where((s<0)[...,None],mix(np.broadcast_to(base,p.shape),dark,-s),mix(np.broadcast_to(base,p.shape),light,s))
        m=aa(R-r)[...,None];return p*(1-m)+c*m
    def ball(p,r0):
        m=aa(r0-r)[...,None];h=np.clip(1-np.hypot(X+r0*.35,y0+r0*.35)/(r0*1.4),0,1)
        c=mix(np.broadcast_to(D,p.shape),L,h**1.6*.75);return p*(1-m)+c*m
    lo=L*.80;dl=mix(np.broadcast_to(L,(1,1,3)),D,np.array([[.42]]))[0,0];hi=np.array([226,233,247.])
    md=D+(L-D)*.2;mh=D+(L-D)*.5;dk=D*.6
    if k==13: p=hollow(p,R,lo,dl,hi)
    if k==14: p=hollow(p,R,md,dk,mh)
    if k==15: p=hollow(p,R,lo,dl,hi);p=mix(p,D,aa(7-r))
    if k==16: p=hollow(p,R,md,dk,mh);p=mix(p,L,aa(7-r))
    if k==17: p=hollow(p,R-1,lo,dl,hi,.7);p=ring(p,R-1,3.5,D);p=mix(p,D,aa(7-r))
    if k==18: p=ring(p,R-1,3.5,D);p=ball(p,10)
    m=inn[...,None];img=img*(1-m)+p*m
    return Image.fromarray(np.clip(img,0,255).astype('uint8')).resize((W*3//2,H*3//2),Image.LANCZOS)
names={13:'13  Hollow, light',14:'14  Hollow, dark',15:'15  Light with dot',16:'16  Dark with dot',17:'17  Ring, hollow, dot',18:'18  Ring and marble'}
im=Image.new('RGB',(900,870),tuple(int(v) for v in BG));d=ImageDraw.Draw(im)
for i,k in enumerate(names):
    x=20+(i%2)*440;y=15+(i//2)*285;im.paste(tile(k),(x,y));d.text((x+210,y+246),names[k],font=ImageFont.truetype(f,22),fill=tuple(int(v) for v in L),anchor='mm')
im.save('/mnt/project-files/puck-firmware/previews/home-hollow-and-dot.png')
