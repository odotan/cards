import json
P='/mnt/project-files/puck-firmware/docs/coin-colors.json';j=json.load(open(P));W='#FFFFFF'
rgb=lambda c:[int(c[i:i+2],16) for i in(1,3,5)]
def mix(a,b,t):return '#'+''.join('%02X'%round(p+(q-p)*t) for p,q in zip(rgb(a),rgb(b)))
f=lambda v:v/255/12.92 if v/255<=.04045 else ((v/255+.055)/1.055)**2.4
lum=lambda c:sum(k*f(v) for k,v in zip((.2126,.7152,.0722),rgb(c)))
def R(a,b):a,b=sorted((lum(a),lum(b)));return (b+.05)/(a+.05)
ink={'xlm':'#000000','zec':'#231F20','near':'#000000','rune':'#33FF99'}
ch={'btc':None,'eth':"The best known Ethereum icon, white on this blue. ethereum.org names no single color: its own purple diamond file is grayer, and it also gives a gray and a white one",
'xrp':"The official mark is black and white; this near-black with white is its own coin icon",
'sol':"The mark is a gradient from this purple to green #14F195, often on black; the brand's purple with the white mark is taken, as one flat color can't carry the gradient and three coins are near-black already",
'trx':"White on red is one of the versions its guidelines allow",
'doge':"The best known coin icon, white on gold; no official brand page found",
'xlm':"The mark is officially black, also shown on white; the brand's own yellow is taken as the circle",
'zec':"Zcash's own icon file: a dark Z on yellow. Many sites show an unofficial white Z",
'near':"The mark is black; the brand's green is taken as the circle",
'atom':"The logo file has gray-white rings on this near-black; the best known icon has them white",
'algo':"The current brand blue with the white mark; older files are black and white",
'vet':"The best known coin icon, white on light blue. vechain.org now also has a purple #7266FF, close to Ethereum's and Solana's",
'rune':"The bolt is a gradient from this green to #00CCFF on near-black; the green end is taken"}
src={'zec':"zcash-icon-fullcolor.svg in zcash/logos on GitHub",'kas':"kaspanet/rusty-kaspa on GitHub; the logo file in aspectron/kaspa-ng is white and #6FC7BA",'trx':"tron.network brand guidelines PDF",'xlm':"stellar/stellar-design-system on GitHub"}
out=[]
for c in j['coins']:
    i=c['id'];c['fill']={'zec':'#F4B728'}.get(i,c['fill']);F=c['fill'];K=ink.get(i,W)
    old=mix(F,W,.88);dk=mix(F,'#000000',.82);same=i=='rune'
    al,ad=(K,F) if same else ((old,F) if R(old,F)>=3.2 and i!='dash' else (F,dk))
    t=0;ai=ad
    while R(al,ai)<4.5:t+=.02;ai=mix(ad,'#000000',t)
    t=0;m=F
    while R(K,m)<3:t+=.01;m=mix(F,'#000000',t)
    o={'id':i,'name':c['name'],'fill':F,'ink':K,'inverse_fill':K,'inverse_ink':m,'address_fill':al,'address_ink':ai,'source':src.get(i,c['source'])}
    if ch.get(i):o['choice']=ch[i]
    if m!=F:o['inverse_note']="the mark is %d%% darker than the brand color, just enough to read 3 to 1 on white"%round(t*100)
    out.append(o);print(i,F,K,'%.1f'%R(F,K),'inv',K,m,'%.1f'%R(K,m),'addr',al,ai,'%.1f'%R(al,ai))
j={'note':"Each coin's own logo colors (Ofir 2026-12-26 02:38: 'let's try to stick to the real logos as much as we can'). fill is the circle, ink the logo and the letters: the official pair, whatever its contrast. The inverse, on a press or a tap, swaps the two; only where the brand color was too weak on white is its mark a little darker (inverse_ink). Plain white is right here, on coins only. address_fill and address_ink are the coin's address screen: never plain white, always dark on light so a phone can read the code, 4.5 to 1 or better. Checked 2026-12-26. CoinMarketCap and CoinGecko were not used.",'coins':out}
json.dump(j,open(P,'w'),indent=1,ensure_ascii=False)
