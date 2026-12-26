from PIL import Image,ImageDraw,ImageFont
import glob,math
D=(28,40,64);L=(200,211,234);BG=(15,20,32);S=4
f=[g for g in glob.glob('/usr/share/fonts/**/*.ttf',recursive=True) if 'Sans-Bold' in g or 'Montserrat' in g]
F=lambda s:ImageFont.truetype(sorted(f)[0],s*S)
W,H=860,960
im=Image.new('RGB',(W*S,H*S),BG);d0=ImageDraw.Draw(im)
def el(d,x,y,r,fill=None,o=None,w=0):
    d.ellipse([(x-r)*S,(y-r)*S,(x+r)*S,(y+r)*S],fill=fill,outline=o,width=int(w*S))
def mark(d,k,x,y,R=21,w=4,ink=D):
    if k==1: el(d,x,y,R,o=ink,w=w);el(d,x,y,6.5,fill=ink)
    if k==2: el(d,x,y+3,R-3,o=ink,w=w);el(d,x,y+3-(R-3)+2+7,6.8,fill=ink)
    if k==3:
        el(d,x,y,R,o=ink,w=w);el(d,x-7.6,y+4,5.6,fill=ink);el(d,x+7.6,y+4,5.6,fill=ink);el(d,x,y-8,4.4,fill=ink)
    if k==4: el(d,x,y,R,fill=ink);el(d,x-6,y-6,8,fill=L)
names={1:'1  Ring and dot',2:'2  Ring and ball',3:'3  Home in small',4:'4  One eye'}
for i,k in enumerate((1,2,3,4)):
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
im.resize((W,H),Image.LANCZOS).save('/mnt/project-files/puck-firmware/previews/home-button-icons.png')
