# Which of the app's screens to show in the shared link's picture (Ofir 2026-12-26 16:18). LP: the app's screens drawn by link-parts.mjs
exec(open('/mnt/project-files/puck-firmware/docs/link-looks.py').read())
FACE=look(2,0,0);HF=f;src=open('/mnt/project-files/phrase-to-seed-tools/preview-picture/colorful.py').read()
def make(screens,seed=7):
    import sys;sys.argv=['x','0','/tmp/none.png'];g={'__name__':'c'};a,b=src.split("if kind == '1'");exec(a,g)
    keep=[(685,315,215)]+[(x,y,r) for _,x,y,r in screens]
    for n,x,y,r in screens: g['screen']('sq_'+n,x,y,r)
    g['pack'](g['ALL'],keep,[(30,80)]*4+[(22,62)]*12,seed=seed)
    big=FACE.resize((2400,1260),Image.LANCZOS);g['disc'](big,1370,630,427,685,315,214,20)
    im=g['im'];g['d']=ImageDraw.Draw(im);exec(b[b.index("for y, t, w, px"):].split('\nim.resize')[0],g)
    return im.resize((1200,630),Image.LANCZOS)
A,B_=(1010,200,172),(1050,520,140)
T=((1010,150,148),(1075,410,128),(925,535,92))
V=[('Bitcoin code and Home',(('btc',*A),('home',*B_))),('Bitcoin code and the poem',(('btc',*A),('poem',*B_))),('Bitcoin code and all the coins',(('btc',*A),('coins',*B_))),
('Ethereum code and Home',(('eth',*A),('home',*B_))),('Solana code and the poem',(('sol',*A),('poem',*B_))),('Stellar code and Your wallet',(('xlm',*A),('wallet',*B_))),
('Poem and Home, no code',(('poem',*A),('home',*B_))),('Poem and Bitcoin code',(('poem',*A),('btc',*B_))),('Three: code, poem and Home',(('btc',*T[0]),('poem',*T[1]),('home',*T[2])))]
if __name__=='__main__':
    w,h=640,336;o=Image.new('RGB',(3*w+40,3*(h+44)+10),BG);d=ImageDraw.Draw(o);W=ImageFont.truetype(HF,22)
    for i,(n,q) in enumerate(V):
        x=10+(i%3)*(w+10);y=(i//3)*(h+44);d.text((x+w/2,y+24),'%d  %s'%(i+1,n),font=W,fill=L,anchor='mm');o.paste(make(q).resize((w,h),Image.LANCZOS),(x,y+44))
    o.save('/mnt/project-files/puck-firmware/previews/link-screens.png')
