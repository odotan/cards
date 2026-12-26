from PIL import Image,ImageDraw,ImageFont
import math,glob
D=(28,40,64);L=(200,211,234);BG=(24,24,28);S=4
f=sorted(g for g in glob.glob('/usr/share/fonts/**/*.ttf',recursive=True) if 'Sans-Bold' in g)[0]
def bez(p,n=60):
    o=[]
    for i in range(n+1):
        t=i/n;q=[tuple(a) for a in p]
        while len(q)>1:q=[((1-t)*a[0]+t*b[0],(1-t)*a[1]+t*b[1]) for a,b in zip(q,q[1:])]
        o.append(q[0])
    return o
def line(d,pts,w,c=L):
    for a,b in zip(pts,pts[1:]):
        n=max(1,int(math.hypot(b[0]-a[0],b[1]-a[1])*2))
        for i in range(n+1):
            x=a[0]+(b[0]-a[0])*i/n;y=a[1]+(b[1]-a[1])*i/n;d.ellipse([(x-w/2)*S,(y-w/2)*S,(x+w/2)*S,(y+w/2)*S],fill=c)
def rrect(x0,x1,top,bot,r):
    p=[(x0,y) for y in range(int(bot),int(top+r),-1)]+[(x0,top+r)]
    p+=[(x0+r-r*math.cos(t*math.pi/40),top+r-r*math.sin(t*math.pi/40)) for t in range(21)]
    p+=[(x1-r+r*math.sin(t*math.pi/40),top+r-r*math.cos(t*math.pi/40)) for t in range(21)]
    return p+[(x1,y) for y in range(int(top+r),int(bot)+1)]
def face(kind,hat):
    im=Image.new('RGB',(368*S,368*S),BG);d=ImageDraw.Draw(im);d.ellipse([4*S,4*S,364*S,364*S],fill=D)
    dy=8;E=182+dy
    def el(x,y,r,c):d.ellipse([(x-r)*S,(y-r)*S,(x+r)*S,(y+r)*S],fill=c)
    x0,x1=109,259;top=86+dy
    if kind==0: b=bez([(x0,162+dy),(x0,58+dy),(259,58+dy),(x1,162+dy)]);w=6
    if kind==1: b=rrect(x0,x1,top,162+dy,30);w=6
    if kind==2: b=rrect(x0,x1,top,162+dy,16);w=6
    if kind==3: b=rrect(x0,x1,top,162+dy,30);w=6
    if hat:
        cw=44; by=(98 if kind==0 else 94)+dy
        b2=[p for p in b if p[1]>by]; l=[p for p in b2 if p[0]<184];r=[p for p in b2 if p[0]>184]
        if kind==0: line(d,l,w);line(d,r,w)
        else:                                     # the hat as wide as the band: it goes in up to the inside corners
            by=top+26;line(d,[p for p in b if p[1]>by and p[0]<184],w);line(d,[p for p in b if p[1]>by and p[0]>184],w)
        if kind==0: t=by;cx0,cx1,h,o=141,227,54,21
        else: t=by;cx0,cx1,h,o=x0+4,x1-4,66,22
        line(d,bez([(cx0-o,t-6),(cx0+9,t+1),(cx1-9,t+1),(cx1+o,t-6)]),5)
        line(d,[(cx0,t-3)]+bez([(cx0+1,t-10),(cx0+5,t-h),(cx1-5,t-h),(cx1-1,t-10)])+[(cx1,t-3)],5)
    else: line(d,b,w)
    if kind==3 and not hat: line(d,[(150,top),(218,top)],15)
    for x in(153,215): el(x,E,25,L);el(x,E,11,D)
    el(184,E+27,6,L)
    line(d,bez([(131,142+dy),(147,133+dy),(160,134+dy),(173,138+dy)]),7);line(d,bez([(195,138+dy),(208,134+dy),(221,133+dy),(237,142+dy)]),7)
    line(d,bez([(158,228+dy),(172,250+dy),(196,250+dy),(210,228+dy)]),5)
    for x in(95,245): d.rounded_rectangle([x*S,(E-22)*S,(x+27)*S,(E+27)*S],radius=9*S,fill=L)
    c=(184,282)
    for s in(-1,1):
        line(d,bez([(184+s*10,c[1]-7),(184+s*30,c[1]-22),(184+s*43,c[1]-28),(184+s*42,c[1]-12)])+bez([(184+s*42,c[1]-12),(184+s*39,c[1]),(184+s*42,c[1]+12)])+bez([(184+s*42,c[1]+12),(184+s*43,c[1]+28),(184+s*30,c[1]+22),(184+s*10,c[1]+7)]),5)
    d.rounded_rectangle([174*S,(c[1]-10)*S,194*S,(c[1]+10)*S],radius=7*S,outline=L,width=5*S)
    return im.resize((300,300),Image.LANCZOS)
o=Image.new('RGB',(1240,680),BG);d=ImageDraw.Draw(o)
for i,n in enumerate(('Now, round','1  Soft square','2  Square','3  Square, padded')):
    x=10+i*308;o.paste(face(i,False),(x,8));o.paste(face(i,True),(x,318));d.text((x+150,650),n,font=ImageFont.truetype(f,20),fill=L,anchor='mm')
o.save('/mnt/project-files/puck-firmware/previews/headphone-shapes.png')
