# The trackpad's four arrows as the tips of one wide diamond, or the ends of an ellipse (Ofir 2026-12-26 16:38); Bitcoin all white
import importlib.util,math
sp=importlib.util.spec_from_file_location('sf','screens-fix.py');sf=importlib.util.module_from_spec(sp);sp.loader.exec_module(sf)
from PIL import Image,ImageDraw,ImageFont
R=sf.R;P=sf.P;c=.775;a_,b_=.36,.108
def line(d,q,k,w):
    q=[P(u,c+v) for u,v in q];d.line(q,fill=k,width=w,joint='curve')
    for x,y in(q[0],q[-1],q[len(q)//2]): d.ellipse((x-w/2,y-w/2,x+w/2,y+w/2),fill=k)
E=lambda t:(a_*math.cos(t),b_*math.sin(t))
def lens(t):  # two shallow curves that meet in a point left and right
    return t
def pad(im,kind,ink,bg,name,guide=False):
    al=im.split()[3];b=im.convert('RGB');k=sf.hx(ink);g=sf.hx(bg);d=ImageDraw.Draw(b)
    d.rectangle((*P(-.3,.73),*P(.3,.86)),fill=g);w=9;s=.20;V=[(a_,0),(0,b_),(-a_,0),(0,-b_)]
    if guide: 
        q=[P(u,c+v) for u,v in V] if kind=='diamond' else [P(E(i/60*2*math.pi)[0],c+E(i/60*2*math.pi)[1]) for i in range(60)]
        d.line(q+q[:1],fill=sf.mix(g,k,.22),width=5,joint='curve')
    if kind=='diamond':
        for i in range(4):
            p,l,r=V[i],V[i-1],V[(i+1)%4];line(d,[(p[0]+(l[0]-p[0])*s,p[1]+(l[1]-p[1])*s),p,(p[0]+(r[0]-p[0])*s,p[1]+(r[1]-p[1])*s)],k,w)
    if kind=='ellipse':
        for m,h in((0,.75),(math.pi/2,.24),(math.pi,.75),(-math.pi/2,.24)): line(d,[E(m-h+2*h*i/40) for i in range(41)],k,w)
    d.text(P(0,c),name,font=sf.f(.066),fill=k,anchor='mm');b.putalpha(al);return b
sf.IK=(255,255,255);X,K='#3FD6C8','#06332F'
if __name__=='__main__':
    q=lambda:sf.qr('above');p=lambda:sf.poem(X,K,sf.LONG,('#F0EDC2','#494612'),(K,X),(K,X))
    N=[('A  Tips of a diamond','diamond',0),('B  Ends of an ellipse','ellipse',0),('How A is made','diamond',1),('How B is made','ellipse',1)]
    D=560;o=Image.new('RGB',(4*(D+24)+24,2*(D+16)+76),(24,24,28));d=ImageDraw.Draw(o);T=ImageFont.truetype(sf.F+'SemiBold.otf',34)
    for i,(n,k,gd) in enumerate(N):
        x=24+i*(D+24);d.text((x+D/2,34),n,font=T,fill=(200,211,234),anchor='mm')
        for j,m in enumerate((pad(q(),k,'#494612','#F0EDC2','Addresses',gd),pad(p(),k,X,K,'Any text',gd))):
            m=m.resize((D,D),Image.LANCZOS);o.paste(m,(x,66+j*(D+16)),m)
    o.save('/mnt/project-files/puck-firmware/previews/pad-tips.png',optimize=True)
