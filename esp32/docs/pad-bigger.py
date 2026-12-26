# The bottom arc in three sizes: tap only, with a swipe, and under the finger (Ofir 2026-12-26 16:49: "when we need to swipe on that area, then we actually make it bigger")
import importlib.util,math
def mod(n,f):
    s=importlib.util.spec_from_file_location(n,f);m=importlib.util.module_from_spec(s);s.loader.exec_module(m);return m
ps=mod('ps','pad-shallow.py');sf,pa=ps.sf,ps.pa
from PIL import Image,ImageDraw,ImageFont,ImageFilter
X,K='#3FD6C8','#06332F';S=ps.S;arc0=sf.arcbar;ball0=sf.ball
def screen(top,pads,sc=1.0,finger=None):
    sf.arcbar=lambda im,bg,ink,w,style='plain',t=.60:arc0(im,bg,ink,'',style,top);dy=min(0,top-.60)
    sf.ball=lambda im,u,v,*a,**k:ball0(im,u*(1.06 if dy else 1),v+dy*.9,*a,**k)
    L=sf.LONG if top>=.6 else sf.LONG
    im=sf.poem(X,K,L,('#F0EDC2','#494612'),(K,X),(K,X));sf.arcbar,sf.ball=arc0,ball0
    pa.TOP=top;pa.CY=top+pa.R2
    if pads: b=pad(im,17,.145*sc,.088*sc)
    else:
        C0,R0=sf.C,sf.R;b=im.resize((sf.N*S,)*2,Image.LANCZOS);sf.C,sf.R=C0*S,R0*S;al=b.split()[3];b=b.convert('RGB');ImageDraw.Draw(b).text(sf.P(0,(top+1)/2),'Any text',font=sf.f(.066),fill=sf.hx(X),anchor='mm');b.putalpha(al);sf.C,sf.R=C0,R0
    pa.TOP=.60;pa.CY=.60+pa.R2
    if finger:
        g=Image.new('L',b.size,0);x,y=sf.C*S+finger[0]*sf.R*S,sf.C*S+finger[1]*sf.R*S;r=.135*sf.R*S;ImageDraw.Draw(g).ellipse((x-r,y-r,x+r,y+r),fill=120);b.paste((200,211,234),(0,0),g.filter(ImageFilter.GaussianBlur(4)))
    return b
def pad(im,deg,half,T):
    C0,R0=sf.C,sf.R;b=im.resize((sf.N*S,)*2,Image.LANCZOS);sf.C,sf.R=C0*S,R0*S;pa.sf.C,pa.sf.R=sf.C,sf.R
    try:
        al=b.split()[3];b=b.convert('RGB');k=sf.hx(X);d=ImageDraw.Draw(b);W=10*S;A,B,Xx,Y=pa.shape(.085);xs=[Xx-T+T*i/6 for i in range(7)]
        for s in(1,-1): pa.stroke(d,[(s*x,pa.up(B,x)) for x in xs]+[(s*x,pa.lo(A,x)) for x in xs[::-1][1:]],k,W)
        u,l=pa.up(B,0),pa.lo(A,0);h=half*math.tan(math.radians(deg));pa.stroke(d,[(-half,u+h),(0,u),(half,u+h)],k,W);pa.stroke(d,[(-half,l-h),(0,l),(half,l-h)],k,W)
        d.text(sf.P(0,(u+l)/2),'Any text',font=sf.f(.066),fill=k,anchor='mm');b.putalpha(al)
    finally: sf.C,sf.R=C0,R0;pa.sf.C,pa.sf.R=C0,R0
    return b
if __name__=='__main__':
    D=700;o=Image.new('RGB',(3*(D+24)+24,D+90),(24,24,28));d=ImageDraw.Draw(o);T=ImageFont.truetype(sf.F+'SemiBold.otf',34)
    for i,(n,m) in enumerate((('Only a tap: low',screen(.72,False)),('With a swipe: taller',screen(.60,True)),('While you swipe: taller still',screen(.50,True,1.1,(.20,.80))))):
        x=24+i*(D+24);d.text((x+D/2,34),n,font=T,fill=(200,211,234),anchor='mm');q=m.resize((D,D),Image.LANCZOS);o.paste(q,(x,64),q)
    o.save('/mnt/project-files/puck-firmware/previews/pad-bigger.png',optimize=True)
