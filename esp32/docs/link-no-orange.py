# The link's picture on the base background, without the orange screen (Ofir 2026-12-26 17:13: "The background in all of them should be... the base colors. And I actually don't like this orange thing")
exec(open('link-palettes.py').read().split("\nif __name__")[0])
import json,numpy as np,zxingcpp
def cmods(t):
    a=np.array(zxingcpp.write_barcode(zxingcpp.BarcodeFormat.QRCode,t,0,0,0));a=a<128;ys,xs=np.where(a);return a[ys.min():ys.max()+1,xs.min():xs.max()+1]
def logo(c):  # the coin's own mark, off the app's marble
    b=COI[c];x,y,r=b['x']*UU,b['y']*UU,b['r']*UU;q=CPP.crop(tuple(int(v) for v in(x-r*.6,y-r*.66,x+r*.6,y+r*.27)));a=np.asarray(q.convert('RGB')).astype(float)
    bg=np.median(a.reshape(-1,3),0);k=np.argmin(bg);m=np.clip((a[...,k]-bg[k]-14)/(255-bg[k]-24),0,1);M=Image.fromarray((m*255).astype('uint8'));return M.crop(M.point(lambda v:255*(v>90)).getbbox())
JJ=json.load(open('/tmp/lq/btc.json'))['coins'];CPP=Image.open('/tmp/lq/coins.png').convert('RGB');UU=CPP.size[0]/(2*JJ['cx']);COI={b['coin']:b for b in JJ['balls'] if b['coin']}
def coinscreen(c,bg,addr,amt,arc,name):
    IK=(255,255,255);im=sf.arcbar(sf.disc(bg),*arc,'Addresses','plain');d=ImageDraw.Draw(im);P,f=sf.P,sf.f;R=sf.R
    T=logo(c);h=int((.15 if c=='sol' else .19)*R);w=int(T.width*h/T.height);T=T.resize((w,h),Image.LANCZOS);x,y=P(0,-.82);im.paste(IK,(int(x-w/2),int(y-h/2)),T)
    d.text(P(0,-.67),amt,font=f(.075),fill=IK,anchor='mm');n=(len(addr)+1)//2
    for i in(0,1): d.text(P(0,-.555+i*.08),addr[i*n:i*n+n],font=f(.066),fill=IK,anchor='mm')
    m=cmods(addr);k=len(m);s=int(.8*R/k);o=sf.C-s*k/2
    for i in range(k):
        for j in range(k):
            if m[i,j]: d.rectangle((o+j*s,o+i*s,o+j*s+s-1,o+i*s+s-1),fill=IK)
    d.text(P(0,.51),'1',font=f(.13),fill=IK,anchor='mm')
    for (ic,b,q),(u,v) in zip(sf.G,[(-.72,.32),(-.56,.52),(.56,.52),(.72,.32)]): sf.ball(im,u,v,.105,b,q,ic)
    p=PS.pad(sf.rim(im),arc[1],arc[0],'Addresses',17,.145);o=Image.new('RGB',p.size,(200,211,234));o.paste(p,(0,0),p);o.resize((1170,1170),Image.LANCZOS).save('/tmp/lq/sq_'+name+'.png')
import importlib.util
sp=importlib.util.spec_from_file_location('ps','pad-shallow.py');PS=importlib.util.module_from_spec(sp);sp.loader.exec_module(PS);sf=PS.sf
coinscreen('eth','#4A63D6','0x9858EfFD232B4033E47d90003D41EC34EcaEda94','0.1234567 ETH',('#F0EDC2','#494612'),'qE')
coinscreen('sol','#8A3DF0','HAgk14JpMQLgt6rVgv7cBQFJWFto5Dqxi472uT3DKpqk','12.345678 SOL',('#F0EDC2','#494612'),'qS')
base=('#C8D3EA','#E8EEF9');S1=SC[0];lo=(1030,470,146)
V=[('Poem and Ethereum',[S1,('qE',*lo)],['sol','xlm','vet','trx']),('Poem and Solana',[S1,('qS',*lo)],['eth','xlm','vet','near']),('Poem and Home',[S1,('home',*lo)],['eth','sol','btc','xlm']),('Only the poem, bigger',[('pT',1010,315,176)],['eth','btc','sol','xlm'])]
if __name__=='__main__':
    w,h=900,472;H=h+50;o=Image.new('RGB',(2*w+30,2*H+10),BG);d=ImageDraw.Draw(o);W=ImageFont.truetype(HF,26);S0=list(SPOT)
    for i,(n,sc,co) in enumerate(V):
        SC=sc;SPOT=S0 if len(sc)==2 else [(498,90,58),(500,544,60),(905,80,56),(905,552,52)]
        im=pal((n,*base,co));im.save('/mnt/project-files/phrase-to-seed-tools/previews/link-base-%d.png'%(i+1),optimize=True);x=10+(i%2)*(w+10);y=(i//2)*H
        d.text((x+8,y+26),'%d  %s'%(i+1,n),font=W,fill=L,anchor='lm');o.paste(im.resize((w,h),Image.LANCZOS),(x,y+50))
    o.save('/mnt/project-files/puck-firmware/previews/link-base.png',optimize=True)
