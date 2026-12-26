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
    if k==5: bar(d,x,543,222,270,8.5,6)
    if k==6: bar(d,x,180,160,90,13,6)
    if k==7: bar(d,x,543,228,270,4.5,5);bar(d,x,543,215,270,8.5,5)
    if k==8: bar(d,x,543,229,270,6,5);el(d,x,337,9,fill=D)
names={5:'5  Curved bar',6:'6  Bar along the rim',7:'7  Two lines rising',8:'8  Bar and ball'}
for i,k in enumerate((5,6,7,8)):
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
im.resize((W,H),Image.LANCZOS).save('/mnt/project-files/puck-firmware/previews/home-swipe-icons.png')
