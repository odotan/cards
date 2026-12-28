"""falls_add.py: the falls that the new recording has and main/circles_ready.inc hasn't yet, added to it. The recording alone holds only the screens its walk came to"""
import re,subprocess,sys
P='/home/claude/cards/esp32/main/circles_ready.inc'; N='/tmp/falls/new.inc'
def parse(p):
    s=open(p).read(); F=dict(re.findall(r'static const int16_t FALL_(\d+)\[\] = \{ (.*?) \};',s))
    return s,[[m[1],m[2].strip(),m[3],m[4],m[5],F.get(m[6][5:]) if m[6]!='NULL' else None] for m in re.finditer(r'^    \{ (\d+), \{ (.*?) \}, \{ (\{ .*?\}) \}, (\d+), (\d+), (\S+) \},$',s,re.M)]
subprocess.run(['python3','/home/user/hr/falls_make.py',N,'/tmp/falls/a.bin'],check=True)
s,A=parse(P); _,B=parse(N); have={r[1] for r in A}; new=[r for r in B if r[1] not in have]; now={r[1]:r for r in B if r[5]}; more=[r[1] for r in A if not r[5] and r[1] in now]; A=[now[r[1]] if r[1] in more else r for r in A]+new   # one that had only its places gets its fall
head=s[:s.index('static const int16_t FALL_')]; struct=re.search(r'static const struct \{.*?READY\[\] = \{\n',s)[0]; tail='};\n'
o=head+''.join('static const int16_t FALL_%d[] = { %s };\n'%(i,r[5]) for i,r in enumerate(A) if r[5])+struct+''.join('    { %s, { %s }, { %s }, %s, %s, %s },\n'%(*r[:5],'FALL_%d'%i if r[5] else 'NULL') for i,r in enumerate(A))+tail
open(P,'w').write(o); print('added',[(r[0],r[1],r[3]) for r in new],'falls for',more,'now',len(A))
