from PIL import Image,ImageDraw,ImageFont
import glob,math
D=(28,40,64);L=(200,211,234);BG=(15,20,32);S=4
f=[g for g in glob.glob('/usr/share/fonts/**/*.ttf',recursive=True) if 'Sans-Bold' in g or 'Montserrat' in g]
F=lambda s:ImageFont.truetype(sorted(f)[0],s*S)
W,H=860,960
im=Image.new('RGB',(W*S,H*S),BG);d0=ImageDraw.Draw(im)
def el(d,x,y,r,fill=None,o=None,w=0):
    d.ellipse([(x-r)*S,(y-r)*S,(x+r)*S,(y+r)*S],fill=fill,outline=o,width=int(w*S))
def bar(d,cx,cy,r,mid,half,w,ink=D):
    n=80
    for i in range(n+1):
        t=math.radians(mid-half+2*half*i/n)
        el(d,cx+r*math.cos(t),cy+r*math.sin(t),w/2,fill=ink)
def mark(d,k,x,y):
    y=y+1
    if k==9: el(d,x,y,23,o=D,w=3.5);el(d,x,y,12,o=D,w=3.5)
    if k==10:
        for i in range(24):
            t=i/23;r=23*(1-t)+0.1
            c=tuple(int(D[j]+(L[j]-D[j])*(.12+.33*t)) for j in range(3))
            el(d,x+3*t,y+4*t,r,fill=c)
        el(d,x,y,24,o=D,w=3)
    if k==11: el(d,x,y,23,o=D,w=3.5);d.rounded_rectangle([(x-8)*S,(y-8)*S,(x+8)*S,(y+8)*S],radius=4*S,fill=D)
    if k==12: el(d,x,y,23,o=D,w=3.5);bar(d,x,y-8,18,90,30,4.5)
names={9:'9  Ring in a ring',10:'10  Hollow button',11:'11  Ring and square',12:'12  Ring and smile'}
for i,k in enumerate((9,10,11,12)):
    cx=220+(i%2)*420;cy=205+(i//2)*470;R=180
    t=Image.new('RGB',(2*R*S,2*R*S),D);d=ImageDraw.Draw(t)
    for sx in(-1,1):
        el(d,R+sx*30,75,24,fill=L);el(d,R+sx*30-7,68,10,fill=D)
    for x,y,r,c in((95,195,62,(200,221,234)),(235,205,68,(232,196,198))): el(d,x,y,r,fill=c)
    el(d,R,289+250,250,fill=D);el(d,R,293+250,250,fill=L)
    mark(d,k,R,328)
    m=Image.new('L',t.size,0);ImageDraw.Draw(m).ellipse([0,0,t.size[0]-1,t.size[1]-1],fill=255)
    im.paste(t,(int((cx-R)*S),int((cy-R)*S)),m)
    el(d0,cx,cy,R+4,o=L,w=3)
    d0.text((cx*S,(cy+R+28)*S),names[k],font=F(20),fill=L,anchor='mm')
im.resize((W,H),Image.LANCZOS).save('/mnt/project-files/puck-firmware/previews/home-classic-icons.png')
