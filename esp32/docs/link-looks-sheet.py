exec(open('/mnt/project-files/puck-firmware/docs/link-looks.py').read())
N=[('Headphones and cap',75,123),('Headphones',0,120),('Ear buds and cap',75,1),('Ear buds',0,1),('Just the cap',75,0),('Just him',0,0)]
G=[(0,i) for i in range(6)]+[(1,1),(1,3),(1,5),(2,1),(2,3),(2,5)]
w,h=640,336;o=Image.new('RGB',(3*w+40,4*(h+44)+10),BG);d=ImageDraw.Draw(o);W=ImageFont.truetype(f,22)
for i,(k,j) in enumerate(G):
    n,a,e=N[j];x=10+(i%3)*(w+10);y=(i//3)*(h+44)
    d.text((x+w/2,y+24),'%d  %s'%(i+1,n),font=W,fill=L,anchor='mm');o.paste(look(k,a,e).resize((w,h),Image.LANCZOS),(x,y+44))
o.save('/mnt/project-files/puck-firmware/previews/link-looks.png')
