import re,subprocess
t=subprocess.check_output("TZ=Asia/Jerusalem date -d '+2 min' +%H:%M",shell=True,text=True).strip()
def both(s):
    s=re.sub(r"\bname\(",'nameOn(',s); s=s.replace('\u0000','')
    s=re.sub(r"(?<![\w.'-])screen\(",'toRim(',s)
    s=s.replace("n ? n + ' more coin' + (n > 1 ? 's' : '') : 'More coins'","'Add coins'").replace("'MORE COINS'","'ADD COINS'").replace("'Tap More coins'","'Tap Add coins'").replace("'More coins'","'Add coins'")
    a="const loop = t => { if (seen) tick(clamp((t - last) / 1000, .001, .033)); last = t; requestAnimationFrame(loop); };"
    assert s.count(a)==1; return s.replace(a,"const loop = t => { requestAnimationFrame(loop); const dt = clamp((t - last) / 1000, .001, .033); last = t; if (seen) tick(dt); };")
s=both(open('page.src.html').read()); d=both(open('drawer.html.src').read())
def r(a,b):
    global s
    assert s.count(a)==1,(s.count(a),a); s=s.replace(a,b)
r("<title>More coins preview","<title>Add coins preview"); r('aria-label="More coins as"','aria-label="Add coins as"'); r("<span>More coins as</span>","<span>Add coins as</span>")
r("grid-template-columns:clamp(140px,38vw,300px) minmax(0,1fr);","grid-template:minmax(0,1fr)/clamp(140px,38vw,300px) minmax(0,1fr);")
r("grid-template-columns:1fr;grid-template-rows:auto minmax(0,1fr)}","grid-template:auto minmax(0,1fr)/minmax(0,1fr)}")
r("padding:12px 0 30vh 12px}","padding:12px 8px 30vh 12px}"); r(".name{display:flex;justify-content:space-between;align-items:baseline}",".name{display:flex;justify-content:space-between;align-items:baseline;gap:4px}.name,.pick>span{font-size:14px}")
r("output{font-size:22px;","output{font-size:20px;")
r("() => { if (!view) { wanted = true; open = false; touched = true; demo = null; } });","() => { touched = true; if (!view) { wanted = true; open = false; demo = null; } else if (!view.back && !view.pull) { view.across = wheel === 3; view.p += view.p > 4 ? -1 : 1; } });   // with a coin open it rolls once into its new place")
s=re.sub(r'(id="news">).*?</p>',lambda m:m[1]+f"Version 16, Dec 26 at {t}. New: sliders for both edges, the circle always in view, and Add coins.</p>",s,count=1)
open('page.src.html','w').write(s); open('drawer.html.src','w').write(d)
