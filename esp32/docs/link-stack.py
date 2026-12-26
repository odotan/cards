# The coins of the link's picture stacked next to each other (Ofir 2026-12-26 17:14: "instead of the other coins being... around a few corners, let's put them like kind of stacked next to each other")
exec(open('link-eth.py').read().split("\nif __name__")[0])
CO=['btc','eth','xrp','sol','doge','zec']  # his coins, Ofir 17:14
row=lambda x,y,r,st,n=6:[(x+i*st,y,r) for i in range(n)]
LAY=[('A row under the words',row(98,566,37,57),45),('A row under Jonemo',row(523,577,43,65),0),('A small pile under the words',[(94,584,32),(152,584,32),(210,584,32),(123,533,32),(181,533,32),(152,482,32)],98)]
def stack(k,spots,up):
    import sys;sys.argv=['x','0','/tmp/none.png'];g={'__name__':'c'};a,b=src.split("if kind == '1'");exec(a,g);im=g['im']
    g['screen']('sq_'+k,1030,163,146);g['screen']('sq_qE',1030,470,146);dy=-10 if up==0 else 0
    g['disc'](FACE.resize((2400,1260),Image.LANCZOS),1370,630,427,685,315+dy*2,214,20)
    for c,s in list(zip(CO,spots))[::-1]: g['coin'](c,*s)
    g['d']=ImageDraw.Draw(im);t=b[b.index("for y, t, w, px"):].split('\nim.resize')[0].replace('y * S','(y - %d) * S'%up);exec(t,g);return im.resize((1200,630),Image.LANCZOS)
if __name__=='__main__':
    w,h=900,472;H=h+50;o=Image.new('RGB',(2*w+30,3*H+10),BG);d=ImageDraw.Draw(o);W=ImageFont.truetype(HF,26);n=0
    for i,(t,sp,up) in enumerate(LAY):
        for j,(k,c) in enumerate((('pE1','yellow'),('pE0','turquoise'))):
            n+=1;im=stack(k,sp,up);im.save('/mnt/project-files/phrase-to-seed-tools/previews/link-stack-%d.png'%n,optimize=True);x=10+j*(w+10);y=i*H
            d.text((x+8,y+26),'%d  %s, %s'%(n,t,c),font=W,fill=L,anchor='lm');o.paste(im.resize((w,h),Image.LANCZOS),(x,y+50))
    o.save('/mnt/project-files/puck-firmware/previews/link-stack.png',optimize=True)
