# The pad's arrows from the arc's own shape, drawn smaller inside it: two arcs parallel to its two edges (Ofir 2026-12-26 16:40)
import importlib.util,math
sp=importlib.util.spec_from_file_location('sf','screens-fix.py');sf=importlib.util.module_from_spec(sp);sp.loader.exec_module(sf)
from PIL import Image,ImageDraw,ImageFont
R=sf.R;P=sf.P;TOP=.60;R2=1.35;CY=TOP+R2
def shape(m):
    a,b=1-m,R2-m;y=(a*a-b*b+CY*CY)/(2*CY);x=math.sqrt(a*a-y*y);return a,b,x,y
up=lambda b,x:CY-math.sqrt(b*b-x*x)
lo=lambda a,x:math.sqrt(a*a-x*x)
def stroke(d,q,k,w):
    q=[P(*p) for p in q];d.line(q,fill=k,width=w,joint='curve')
    for x,y in(q[0],q[-1],q[len(q)//2]): d.ellipse((x-w/2,y-w/2,x+w/2,y+w/2),fill=k)
def pad(im,m,ink,bg,name,points=False,guide=False,tip=.115,mid=.085):
    al=im.split()[3];b=im.convert('RGB');k=sf.hx(ink);g=sf.hx(bg);d=ImageDraw.Draw(b);w=10
    d.rectangle((*P(-.3,.73),*P(.3,.86)),fill=g);A,B,X,Y=shape(m)
    if guide:
        xs=[-X+2*X*i/80 for i in range(81)];d.line([P(x,up(B,x)) for x in xs]+[P(x,lo(A,x)) for x in xs[::-1]],fill=sf.mix(g,k,.28),width=5,joint='curve')
    for s in(1,-1):
        xs=[X-tip+tip*i/24 for i in range(25)];stroke(d,[(s*x,up(B,x)) for x in xs]+[(s*x,lo(A,x)) for x in xs[::-1][1:]],k,w)
    if points:
        h=.032;t,u=up(B,0),lo(A,0);stroke(d,[(-mid,t+h),(0,t),(mid,t+h)],k,w);stroke(d,[(-mid,u-h),(0,u),(mid,u-h)],k,w)
    else:
        xs=[-mid+2*mid*i/20 for i in range(21)];stroke(d,[(x,up(B,x)) for x in xs],k,w);stroke(d,[(x,lo(A,x)) for x in xs],k,w)
    d.text(P(0,(up(B,0)+lo(A,0))/2),name,font=sf.f(.066),fill=k,anchor='mm');b.putalpha(al);return b
X,K='#3FD6C8','#06332F'
if __name__=='__main__':
    q=lambda:sf.qr('above');p=lambda:sf.poem(X,K,sf.LONG,('#F0EDC2','#494612'),(K,X),(K,X))
    N=[('The shape inside the arc',dict(m=.085,guide=True)),('1  Its four ends',dict(m=.085)),('2  Points at top and bottom',dict(m=.085,points=True)),('3  Further from the edge',dict(m=.115,points=True))]
    D=560;o=Image.new('RGB',(4*(D+24)+24,2*(D+16)+76),(24,24,28));d=ImageDraw.Draw(o);T=ImageFont.truetype(sf.F+'SemiBold.otf',34)
    for i,(n,a) in enumerate(N):
        x=24+i*(D+24);d.text((x+D/2,34),n,font=T,fill=(200,211,234),anchor='mm')
        for j,m in enumerate((pad(q(),ink='#494612',bg='#F0EDC2',name='Addresses',**a),pad(p(),ink=X,bg=K,name='Any text',**a))):
            m=m.resize((D,D),Image.LANCZOS);o.paste(m,(x,66+j*(D+16)),m)
    o.save('/mnt/project-files/puck-firmware/previews/pad-arcs.png',optimize=True)
