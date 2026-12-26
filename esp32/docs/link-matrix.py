exec(open('/mnt/project-files/puck-firmware/docs/link-looks.py').read())
N=[('Headphones','and cap',75,123),('Headphones,','no cap',0,120),('Ear buds','and cap',75,1),('Ear buds,','no cap',0,1),('Just him','with cap',75,0),('Just him,','no cap',0,0)]
W=ImageFont.truetype(f,24);V=ImageFont.truetype(f,20);X=ImageFont.truetype(f,46)
w,h=560,294;l=170;o=Image.new('RGB',(l+3*(w+10)+5,56+6*(h+10)),BG);d=ImageDraw.Draw(o)
for k,t in enumerate(('A  Coins','B  Screens','C  Coins and screens')): d.text((l+k*(w+10)+w/2,30),t,font=W,fill=L,anchor='mm')
for j,(a,b,c,e) in enumerate(N):
    y=56+j*(h+10);d.text((l/2,y+h/2-36),str(j+1),font=X,fill=L,anchor='mm');d.text((l/2,y+h/2+12),a,font=V,fill=L,anchor='mm');d.text((l/2,y+h/2+38),b,font=V,fill=L,anchor='mm')
    for k in range(3): o.paste(look(k,c,e).resize((w,h),Image.LANCZOS),(l+k*(w+10),y))
o.save('/mnt/project-files/puck-firmware/previews/link-matrix.png')
# his looks alone, same numbers
o=Image.new('RGB',(170+3*342,60+2*342),BG);d=ImageDraw.Draw(o)
for i,t in enumerate(('Headphones','Ear buds','Just him')): d.text((170+i*342+165,30),t,font=W,fill=L,anchor='mm')
for r,t in enumerate(('Cap','No cap')):
    d.text((85,60+r*342+165),t,font=W,fill=L,anchor='mm')
    for i in range(3):
        a,b,c,EX=N[i*2+r];o.paste(face(1,1,c,False).resize((330,330)),(170+i*342,60+r*342));d.text((170+i*342+22,60+r*342+24),str(i*2+r+1),font=W,fill=L,anchor='mm')
o.save('/mnt/project-files/puck-firmware/previews/looks-matrix.png')
