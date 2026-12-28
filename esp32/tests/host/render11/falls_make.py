"""falls_make.py OUT falls.bin...: main/circles_ready.inc from what tests' walk recorded: where each menu's circles come to rest, and every 4th picture of how they fall there"""
import sys; sys.path.insert(0,'/home/user/hr'); from falls import load
seen=set(); R=[]
for p in sys.argv[2:]:
    L=load(p)
    for q,(k,inp,out,fn,st,xy) in enumerate(L):
        key=tuple((round(a[0]*8192),round(a[2]*8192),int(a[5])) for a in inp)
        if key in seen or not inp or inp[0][6]>0: continue   # Home's has places of its own
        seen.add(key); good=(q+1>=len(L) or L[q+1][0]==0) and st>1
        idx=(list(range(0,st-1,4))+[st-1]) if good else []
        R.append((key,out,fn,idx,[round(v*8192) for t in idx for v in xy[2*fn*t:2*fn*(t+1)]]))
o=open(sys.argv[1],'w'); o.write('/* Made by tests/host/render11/falls_make.py from shared/menu.js and shared/styles.js as they are now: for a board that is too slow to work it out.\n   In 8192ths of the glass\'s radius. Each: how many circles; their r, how much they stick in and whether it is the one above; where they come to rest and how big they are there; how many pictures of the fall, of how many circles; the pictures. */\n')
for i,(key,out,fn,idx,v) in enumerate(R):
    if v: assert max(map(abs,v))<32768; o.write('static const int16_t FALL_%d[] = { %s };\n'%(i,','.join(map(str,v))))
o.write('static const struct { uint8_t n; int16_t in[CIRCLES_MAX][3], at[CIRCLES_MAX][3]; uint8_t steps, falls; const int16_t *xy; } READY[] = {\n')
for i,(key,out,fn,idx,v) in enumerate(R):
    o.write('    { %d, { %s }, { %s }, %d, %d, %s },\n'%(len(key),', '.join('{ %d, %d, %d }'%k for k in key),', '.join('{ %d, %d, %d }'%(round(a[3]*8192),round(a[4]*8192),round(a[0]*8192)) for a in out),len(idx),fn if v else 0,'FALL_%d'%i if v else 'NULL'))
o.write('};\n'); o.close(); print(len(R),'layouts',sum(len(r[4]) for r in R)*2,'bytes', max(len(r[3]) for r in R))
