# The link's picture with few coins (Ofir 2026-12-26 17:11: "declutter the preview... maybe four or maybe six or eight... Maybe even three or four"): each coin and screen whole, none cut by the edge
exec(open('link-screens.py').read().split("if __name__=='__main__'")[0])
SC=(('pT',1030,163,146),('qrP',1030,470,146))
SPOT=[(498,90,58),(500,544,60),(800,58,47),(806,574,46),(650,46,33),(655,586,32),(402,36,26),(398,592,27)]
WHO={3:['eth','sol','doge'],4:['eth','sol','doge','xrp'],6:['eth','sol','doge','xrp','near','trx'],8:['eth','sol','doge','xrp','near','trx','xlm','ltc']}
def few(n):
    import sys;sys.argv=['x','0','/tmp/none.png'];g={'__name__':'c'};a,b=src.split("if kind == '1'");exec(a,g)
    for s,x,y,r in SC: g['screen']('sq_'+s,x,y,r)
    for c,(x,y,r) in zip(WHO[n],SPOT): g['coin'](c,x,y,r)
    big=FACE.resize((2400,1260),Image.LANCZOS);g['disc'](big,1370,630,427,685,315,214,20)
    im=g['im'];g['d']=ImageDraw.Draw(im);exec(b[b.index("for y, t, w, px"):].split('\nim.resize')[0],g);return im.resize((1200,630),Image.LANCZOS)
if __name__=='__main__':
    w,h=900,472;o=Image.new('RGB',(2*w+30,2*(h+50)+10),BG);d=ImageDraw.Draw(o);W=ImageFont.truetype(HF,26)
    for i,n in enumerate((3,4,6,8)):
        im=few(n);im.save('/mnt/project-files/phrase-to-seed-tools/previews/link-few-%d.png'%n,optimize=True);x=10+(i%2)*(w+10);y=(i//2)*(h+50)
        d.text((x+w/2,y+26),'%d coins'%n,font=W,fill=L,anchor='mm');o.paste(im.resize((w,h),Image.LANCZOS),(x,y+50))
    o.save('/mnt/project-files/puck-firmware/previews/link-few-coins.png',optimize=True)
