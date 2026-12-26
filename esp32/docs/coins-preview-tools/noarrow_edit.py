import re
NEW="""// A circle's name on its arc: words alone, no arrow (Ofir 2026-12-26 03:30), in the middle of the part of the arc that shows. at is that circle's middle seen from the middle of the one you are in; nearer: how much nearer it has come
const BELOW = [0, ARC.top + ARC.r], ABOVE_AT = [0, -ARC.top - ARC.r], NAME = { at: (ARC.top + 1 - EDGE) / 2, px: .08 };
function name(t, c, at, nearer = 0) { const d = Math.hypot(at[0], at[1]), q = (NAME.at + nearer / 2) / d; word(t, at[0] * q, at[1] * q, NAME.px, c); }
"""
for f in ('page.src.html','drawer.html.src'):
    s=open(f).read()
    i=s.index("// A circle's name on its arc"); j=s.index("\n}\n",i)+3
    s=s[:i]+NEW+s[j:]
    s=re.sub(r"\barrow\(","name(",s)
    if f[0]=='p':
        for a,b in (("word('Drop to put back', 0, .87, .078, INK)","name('Drop to put back', INK, BELOW, HELD)"),("word('Drop to remove', 0, -.87, .078, PAPER)","name('Drop to remove', PAPER, ABOVE_AT, HELD)"),("a swipe on an empty spot, the way the arrow points, brings that circle in","a swipe on an empty spot, away from a neighbor, brings that circle in")):
            assert s.count(a)==1,a; s=s.replace(a,b)
        s=re.sub(r'(id="news">).*?</p>',lambda m:m[1]+"Version 11, Dec 26 at 03:32. New: no more arrows; each name sits in the middle of its arc.</p>",s,count=1)
    assert 'arrow(' not in s,f
    open(f,'w').write(s)
