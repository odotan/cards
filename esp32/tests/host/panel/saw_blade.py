import numpy as np
from PIL import Image
W=360; yy,xx=np.mgrid[0:W,0:W]+.5
def pose(t,T):
    u=min(max(t/T,0),1); z=u*u*(3-2*u); return 180+150*(1-z),180+50*(1-z),80+(180-80)*z
def pic(t,T):   # in the user's view
    x,y,r=pose(t,T); return np.clip(r+.5-np.hypot(xx-x,yy-y),0,1)
SCAN=1/60; ROW=SCAN/W
def run(old,T,draw,phase=0.004):
    # events: (time a panel pixel row of a region is written). panel row Y = user x (turned by 90)
    g=np.zeros((W,W)); evs=[]; t=0.0; frames=[]
    if old:
        while t<T:
            p=pic(t,T); s=t
            for k in range(9):
                s+=draw/9; st=s; 
                evs.append((st,1.44e-3,('cols',k*40,k*40+40),p)); s=max(s,st)
            t=s
    else:
        busy=0
        while t<T:
            p=pic(t,T); e=t+draw; st=max(e,busy); evs.append((st,13e-3,('rows',),p)); busy=st+13e-3; t=max(e,t+.016)
    return evs
def shown(evs,n,phase):   # the picture the panel shows on refresh n
    out=np.zeros((W,W))
    t0=n*SCAN+phase
    for st,dur,reg,p in evs:
        if st>t0+SCAN: break
        # panel row X (user x column) is shown at t0+X*ROW, written at st+dur*X/W
        X=np.arange(W); ok=(st+dur*X/W)<=(t0+X*ROW)
        if reg[0]=='cols': # strip: user rows a..b, all user x
            a,b=reg[1],reg[2]; out[a:b][:,ok]=p[a:b][:,ok]
        else: out[:,ok]=p[:,ok]
    return out
def teeth(img):
    # the edge's distance from its middle, by a circle fitted to it: how far it strays
    e=np.argwhere(np.abs(np.diff((img>.5).astype(int),axis=0))>0); 
    x=e[:,1]+.5; y=e[:,0]+1.0
    if len(x)<30: return 0
    A=np.c_[2*x,2*y,np.ones(len(x))]; s=np.linalg.lstsq(A,x*x+y*y,rcond=None)[0]; r=np.sqrt(s[2]+s[0]**2+s[1]**2); d=np.hypot(x-s[0],y-s[1])-r
    return d.max()-d.min()
for name,old,T,draw in (('1.1.424',True,1.6,.030),('1.1.424 at 45 ms',True,1.6,.045),('1.1.425',False,1.28,.016),('1.1.425 slow 25 ms',False,1.28,.025)):
    evs=run(old,T,draw); v=[]; best=None
    for n in range(6,int(T*60)-8):
        im=shown(evs,n,.004); q=teeth(im); v.append(q)
        if best is None or q>best[0]: best=(q,im)
    print(name,'worst %.1f px, mean %.1f, refreshes with a step over 2 px: %d of %d'%(max(v),np.mean(v),sum(q>2 for q in v),len(v)))
    Image.fromarray((best[1]*255).astype('uint8')).save('/tmp/tear_%s.png'%name.replace(' ','_'))
