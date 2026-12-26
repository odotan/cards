# QR screen and poem screen, new versions (Ofir 2026-12-26 16:22-16:26): code in the center, more colorful poem, no jagged edge
import numpy as np, math
from PIL import Image,ImageDraw,ImageFont,ImageFilter
F='/usr/share/fonts/opentype/inter/Inter-';N=1200;C=N/2;R=C*.955
f=lambda s,w='SemiBold':ImageFont.truetype(F+w+'.otf',int(s*R))
hx=lambda h:tuple(int(h[i:i+2],16) for i in(1,3,5))
mix=lambda a,b,t:tuple(int(x+(y-x)*t) for x,y in zip(a,b))
P=lambda u,v:(C+u*R,C+v*R)
yy,xx=np.mgrid[0:N,0:N];U,V=(xx-C)/R,(yy-C)/R;RR=np.hypot(U,V)
def disc(c):
    c=np.array(hx(c),float);l=c+(255-c)*(.30 if c.sum()>330 else .10);d=c*.86
    t=np.clip(np.hypot(U+.25,V+.3)/1.25,0,1)[...,None];a=l*(1-t)+c*t
    e=np.clip((RR-.80)/.2,0,1)[...,None]**2;a=a*(1-e)+d*e
    g=np.exp(-((RR-.915)/.022)**2)*np.clip(np.cos(np.arctan2(V,U)+2.25),0,1)**3*.75;a=a+(255-a)*g[...,None]
    im=Image.fromarray(a.clip(0,255).astype('uint8'));return im
def arcbar(im,bg,ink,word,style='plain',top=.60):
    r2=1.35;cy=top+r2;m=(np.hypot(U,V-cy)<r2);a=np.asarray(im).astype(float);dd=r2-np.hypot(U,V-cy)
    b=np.array(hx(bg),float);s=np.clip(dd/.04,0,1)[...,None]
    sh=np.exp(-np.clip(-dd,0,1)/.03)*.28*(~m);a=a*(1-sh[...,None])
    col=(b+(255-b)*(.45 if b.sum()>400 else .16))*(1-s)+b*s
    if style!='plain':
        ang=np.arctan2(U,-(V-cy));w=(dd>.05)&(dd<.19);z=(dd-.12)/.07
        sheen=.5+.5*np.cos(ang*4.2+.5);met=np.array(mix(hx(bg),hx(ink),.35),float)
        k=1.18-.55*np.clip(z**2,0,1)
        if style=='smooth': mm=met*(k*(.78+.45*sheen))[...,None]
        if style=='fine': mm=met*(k*(.80+.38*sheen)*(1+.13*np.cos(ang*300)))[...,None]
        if style=='dots':
            q=(ang/.052)%1-.5;h=np.hypot(q*.052*1.23,dd-.12)<.0165;mm=b+0*met;mm=np.where(h[...,None],np.array(hx(ink),float)*.55+b*.45,mm)
        col=np.where(w[...,None],mm,col)
    a=np.where(m[...,None],col,a);im=Image.fromarray(a.clip(0,255).astype('uint8'))
    d=ImageDraw.Draw(im);d.text(P(0,.835 if style!='plain' else .79),word,font=f(.078),fill=hx(ink),anchor='mm');return im
def ball(im,u,v,r,bg,ink,icon=None,lines=None):
    sh=Image.new('L',(N,N),0);x,y=P(u,v);q=r*R;ImageDraw.Draw(sh).ellipse((x-q,y-q+8,x+q,y+q+12),fill=95);sh=sh.filter(ImageFilter.GaussianBlur(9))
    im.paste((20,20,30),(0,0),sh);S=4;b=Image.new('L',(int(2*q)*S,)*2,0);ImageDraw.Draw(b).ellipse((0,0,int(2*q)*S-1,int(2*q)*S-1),fill=255);b=b.resize((int(2*q),)*2,Image.LANCZOS)
    g=np.mgrid[0:int(2*q),0:int(2*q)];w=np.hypot((g[1]-q*.7)/q,(g[0]-q*.6)/q);c=np.array(hx(bg),float)
    im.paste(Image.fromarray((c+(255-c)*np.clip(.5-w*.42,0,1)[...,None]).clip(0,255).astype('uint8')),(int(x-q),int(y-q)),b)
    d=ImageDraw.Draw(im);k=hx(ink)
    if lines:
        for i,t in enumerate(lines): d.text((x,y+(i-(len(lines)-1)/2)*r*.42*R),t,font=f(r*.33),fill=k,anchor='mm')
    e=q/45.;W=int(3.6*e);L=lambda p,**o:d.line([(x+a*e,y+b*e) for a,b in p],fill=k,width=W,joint='curve')
    if icon=='share': L([(0,8),(0,-18)]);L([(-9,-9),(0,-18),(9,-9)]);L([(-17,4),(-17,18),(17,18),(17,4)])
    if icon=='copy': d.rounded_rectangle((x-17*e,y-17*e,x+7*e,y+7*e),5*e,outline=k,width=W);d.rounded_rectangle((x-7*e,y-7*e,x+17*e,y+17*e),5*e,fill=hx(bg),outline=k,width=W)
    if icon=='send': L([(-17,14),(-13,0),(4,-6),(4,-15),(18,0),(4,13),(4,4),(-6,6),(-17,14)])
    if icon=='eye':
        L([(-20,0),(-10,-10),(0,-13),(10,-10),(20,0),(10,10),(0,13),(-10,10),(-20,0)]);d.ellipse((x-6*e,y-6*e,x+6*e,y+6*e),outline=k,width=W)
def eyes(d,v,ink,s=.052):
    if sum(ink)>400: ink=(38,20,63)
    for u in(-.064,.064):
        x,y=P(u,v);q=s*R;d.ellipse((x-q,y-q,x+q,y+q),fill=(238,243,250),outline=ink,width=5);d.ellipse((x-q*.5,y-q*.1,x+q*.5,y+q*.9),fill=ink)
def rim(im,th=0):
    a=np.asarray(im).astype(float);t=np.clip((RR-1)*R+.5,0,1)[...,None];a=a*(1-t)+np.array((28,40,64.))*t
    o=Image.fromarray(a.astype('uint8')).convert('RGBA');m=Image.fromarray((np.clip((C-2-RR*R)+.5,0,1)*255).astype('uint8'));o.putalpha(m);return o
Q=None
def mods():
    global Q
    if Q is None:
        a=np.asarray(Image.open('/tmp/lq/sq_btc.png').convert('L')).astype(float);b=a<80;n=a.shape[0]
        w=b[int(.30*n):int(.70*n),int(.30*n):int(.70*n)];ys,xs=np.where(w);y0,y1,x0,x1=ys.min(),ys.max()+1,xs.min(),xs.max()+1
        Q=np.array([[w[int(y0+(i+.5)*(y1-y0)/25),int(x0+(j+.5)*(x1-x0)/25)] for j in range(25)] for i in range(25)])
    return Q
def code(d,h,ink,cy=0):
    m=mods();n=25;s=2*h*R/n;s=int(round(s));o=C-s*n/2;oy=C+cy*R-s*n/2
    for i in range(n):
        for j in range(n):
            if m[i,j]: d.rectangle((o+j*s,oy+i*s,o+j*s+s-1,oy+i*s+s-1),fill=ink)
def btc(d,u,v,s,ink):  # the official Bitcoin mark (spothq/cryptocurrency-icons), as in the app; never a typed letter (Ofir 16:30)
    x,y=P(u,v);T=Image.open('/mnt/project-files/puck-firmware/docs/btc-official.png').split()[3];T=T.crop(T.getbbox());h=int(s*R*1.05);w=int(T.width*h/T.height);T=T.resize((w,h),Image.LANCZOS);d._image.paste(ink,(int(x-w/2),int(y-h/2)),T)
A='bc1qcr8te4kr609gcawutmrza0j4xv80jy8z306fyu'
def curved(im,text,r,size,ink,span,mid=-90):
    ft=f(size,'SemiBold');W=[ft.getlength(c) for c in text];tot=sum(W);k=span/tot;a=math.radians(mid)-span/2
    for c,w in zip(text,W):
        t=a+w*k/2;a+=w*k;g=Image.new('L',(160,160),0);ImageDraw.Draw(g).text((80,80),c,font=ft,fill=255,anchor='mm')
        g=g.rotate(-math.degrees(t)-90,resample=Image.BICUBIC);x,y=C+r*R*math.cos(t),C+r*R*math.sin(t);im.paste(ink,(int(x-80),int(y-80)),g)
G=[('share','#C8DDEA','#1C3340'),('copy','#F0EDC2','#494612'),('send','#DBEAC8','#31401C'),('eye','#EAC8CF','#411A23')]
OR,IK='#D9730A',(255,255,255)  # Ofir 16:39
def qr(kind,style='plain'):
    im=disc(OR)
    if kind=='above':
        im=arcbar(im,'#F0EDC2','#494612','Addresses',style);d=ImageDraw.Draw(im);d._image=im;btc(d,0,-.82,.17,IK)
        d.text(P(0,-.67),'0.01234567 BTC',font=f(.075),fill=IK,anchor='mm')
        for i in(0,1): d.text(P(0,-.555+i*.08),A[i*21:i*21+21],font=f(.066),fill=IK,anchor='mm')
        code(d,.40,IK);d.text(P(0,.51),'1',font=f(.13),fill=IK,anchor='mm')
        for (ic,b,k),(u,v) in zip(G,[(-.72,.32),(-.56,.52),(.56,.52),(.72,.32)]): ball(im,u,v,.105,b,k,ic)
    if kind=='rim':
        im=arcbar(im,'#F0EDC2','#494612','Addresses',style,.66);d=ImageDraw.Draw(im);d._image=im;curved(im,A,.885,.082,IK,math.radians(172))
        btc(d,-.36,-.655,.15,IK);d.text(P(.06,-.65),'0.01234567 BTC',font=f(.078),fill=IK,anchor='mm')
        code(d,.50,IK);d.text(P(0,.585),'1',font=f(.12),fill=IK,anchor='mm')
        for (ic,b,k),(u,v) in zip(G,[(-.70,.13),(-.70,.38),(.70,.38),(.70,.13)]): ball(im,u,v,.105,b,k,ic)
    if kind=='rimA':
        im=arcbar(im,'#F0EDC2','#494612','Addresses',style);d=ImageDraw.Draw(im);d._image=im;curved(im,A,.885,.082,IK,math.radians(172))
        btc(d,0,-.70,.155,IK);d.text(P(0,-.555),'0.01234567 BTC',font=f(.078),fill=IK,anchor='mm')
        code(d,.44,IK);d.text(P(0,.53),'1',font=f(.12),fill=IK,anchor='mm')
        for (ic,b,k),(u,v) in zip(G,[(-.73,.30),(-.57,.51),(.57,.51),(.73,.30)]): ball(im,u,v,.105,b,k,ic)
    if kind=='big':
        im=arcbar(im,'#F0EDC2','#494612','Addresses',style,.70);d=ImageDraw.Draw(im);d._image=im;btc(d,0,-.85,.16,IK)
        d.text(P(0,-.705),'0.01234567 BTC',font=f(.078),fill=IK,anchor='mm')
        code(d,.56,IK);d.text(P(0,.635),'1',font=f(.10),fill=IK,anchor='mm')
        for (ic,b,k),(u,v) in zip(G,[(-.745,-.13),(-.745,.13),(.745,.13),(.745,-.13)]): ball(im,u,v,.105,b,k,ic)
    return rim(im)
def poem(bg,ink,lines,b1,b2,arc,style='plain',big=False):
    im=disc(bg);k=hx(ink);im=arcbar(im,arc[0],arc[1],'Any text',style);d=ImageDraw.Draw(im);eyes(d,-.755,k)
    if big: s,g,y=.205,.225,-.13
    else: s,g,y=.098,.108,-.115
    n=len(lines);hh=[0]
    for i in range(1,n): hh.append(hh[-1]+(g if (big or i%2) else g*1.5))
    for h,t in zip(hh,lines): d.text(P(0,y-hh[-1]/2+h),t,font=f(s,'Bold' if big else 'SemiBold'),fill=k,anchor='mm')
    ball(im,-.60,.50,.165,b1[0],b1[1],lines=['Another','poem']);ball(im,.60,.50,.165,b2[0],b2[1],lines=['Use this','poem']);return rim(im)
LONG=['In July Emily cleans','elegant white ropes','just as she studies','baggy golden periscopes','She chooses','glassy orange rams','and so she grooms','circular black lambs'];SH=['In May','a red snail','kisses','a whale']
LAV,GL,BU,SA,CI=('#D7C8EA','#2C1C40'),('#C8DDEA','#1C3340'),('#EAC8CF','#411A23'),('#DBEAC8','#31401C'),('#F0EDC2','#494612');inv=lambda p:p[::-1]
COL=[('Sunny yellow','#FFD23F','#3A2E05',LAV,inv(BU),inv(CI)),('Coral pink','#FF9AA2','#411A23',CI,inv(BU),inv(BU)),('Sky blue','#6CC5F5','#0E2C40',CI,inv(GL),inv(GL)),('Fresh green','#9ADB6B','#22340E',CI,inv(SA),inv(SA)),('Violet','#B596F2','#26143F',CI,inv(LAV),inv(LAV)),('Deep violet','#5A34A0','#F0EDC2',LAV,CI,LAV)]
if __name__=='__main__':
    bg=(24,24,28);L=(200,211,234);T=ImageFont.truetype(F+'SemiBold.otf',30);D=600
    def sheet(cells,cols,out,D=D):
        rows=-(-len(cells)//cols);o=Image.new('RGB',(cols*(D+30)+30,rows*(D+86)+20),bg);d=ImageDraw.Draw(o)
        for i,(n,im) in enumerate(cells):
            x=30+(i%cols)*(D+30);y=20+(i//cols)*(D+86);d.text((x+D/2,y+22),n,font=T,fill=L,anchor='mm');q=im.resize((D,D),Image.LANCZOS);o.paste(q,(x,y+50),q)
        o.save(out,optimize=True)
    O='/mnt/project-files/puck-firmware/previews/'
    sheet([('A  Address above the code',qr('above')),('B  Address around the rim, bigger code',qr('rim')),('C  Biggest code, tap it for the address',qr('big')),('D  Address around the rim, buttons as in A',qr('rimA'))],2,O+'qr-screen-versions.png')
    sheet([('%d  %s'%(i+1,c[0]),poem(c[1],c[2],LONG,c[3],c[4],c[5])) for i,c in enumerate(COL)],3,O+'poem-screen-colors.png')
    c=COL[0];sheet([(n,poem(c[1],c[2],SH,c[3],c[4],c[5],s,True)) for n,s in(('Plain arc','plain'),('Smooth metal','smooth'),('Fine lines','fine'),('Dots','dots'))],4,O+'arc-edge-versions.png',480)
