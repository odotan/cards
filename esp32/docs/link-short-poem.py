# The link's picture with a very short poem in big letters (Ofir 2026-12-26 16:24), and the code in the center of its circle (16:22)
import os
exec(open('/mnt/project-files/puck-firmware/docs/link-screens.py').read().split("if __name__")[0])
LPD=os.environ['LP'];INF='/usr/share/fonts/opentype/inter/Inter-Bold.otf'
def bigpoem(lines,name='sq_short',size=.2,gap=.235):
    p=Image.open(LPD+'/sq_poem.png').convert('RGB');n=p.size[0];q=p.resize((900,900),Image.LANCZOS);a=np.asarray(q).astype(float);yy2,xx2=np.mgrid[0:900,0:900];r=450*.95;u,v=(xx2-450)/r,(yy2-450)/r;rr2=np.hypot(u,v)
    reg=(rr2<.9)&(v>-.78)&(v<.70)&~((np.hypot(u+.62,v-.56)<.25)|(np.hypot(u-.62,v-.53)<.25))&(np.hypot(u,v-1.62)>1.02)
    T=[u**i*v**j for i in range(5) for j in range(5-i)];lum=a.sum(2)
    ok=reg&(lum>np.percentile(lum[reg],35));A=np.stack([t[ok] for t in T],1);F=np.stack([t[reg] for t in T],1);best=a.copy()
    for c in range(3): best[...,c][reg]=F@np.linalg.lstsq(A,a[...,c][ok],rcond=None)[0]
    q=Image.fromarray(np.clip(best,0,255).astype('uint8')).resize((1800,1800),Image.LANCZOS);d=ImageDraw.Draw(q);R2=900*.95;fo=ImageFont.truetype(INF,int(size*R2))
    y0=-.19-(len(lines)-1)*gap/2
    for i,t in enumerate(lines): d.text((900,900+(y0+i*gap)*R2),t,font=fo,fill=(28,40,64),anchor='mm')
    q.save(LPD+'/'+name+'.png')
bigpoem(['In May','a red snail','kisses','a whale'])
P6=[('Short poem and Home',(('short',*A),('home',*B_))),('Short poem and Bitcoin code',(('short',*A),('btc',*B_))),('Bitcoin code and short poem',(('btc',*A),('short',*B_))),
('Short poem and Solana code',(('short',*A),('sol',*B_))),('Short poem and all the coins',(('short',*A),('coins',*B_))),('Short poem, code and Home',(('short',*T[0]),('btc',*T[1]),('home',*T[2])))]
if __name__=='__main__':
    w,h=640,336;o=Image.new('RGB',(3*w+40,2*(h+44)+10+210),BG);d=ImageDraw.Draw(o);W=ImageFont.truetype(HF,22)
    for i,(n,q) in enumerate(P6):
        im=make(q);im.save('/mnt/project-files/phrase-to-seed-tools/previews/link-short-%d.png'%(i+1),optimize=True)
        x=10+(i%3)*(w+10);y=(i//3)*(h+44);d.text((x+w/2,y+24),'%d  %s'%(i+1,n),font=W,fill=L,anchor='mm');o.paste(im.resize((w,h),Image.LANCZOS),(x,y+44))
        o.paste(im.resize((300,158),Image.LANCZOS),(20+i*324,2*(h+44)+44))
    d.text((980,2*(h+44)+22),'The same six, as small as in a chat on a phone',font=W,fill=L,anchor='mm')
    o.save('/mnt/project-files/puck-firmware/previews/link-short-poem.png')
