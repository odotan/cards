# compare.py poses.txt web.rgb puck.rgb sheet.png [names]: mean and worst difference where either drew anything; a sheet of web, puck and difference
import sys, numpy as np
from PIL import Image
names = [l.split()[0] for l in open(sys.argv[1])]; S = (len(names), 360, 360, 3)
a, b = (np.memmap(f, np.uint8, 'r', shape=S) for f in sys.argv[2:4]); want = sys.argv[5:]; rows = []; worst = []
for i, n in enumerate(names):
    p, q = a[i].astype(int), b[i].astype(int); d = abs(p - q).max(2); drew = (abs(p - p[0, 0]).max(2) > 9) | (abs(q - q[0, 0]).max(2) > 9)
    worst.append((d[drew].mean(), int((d > 60).sum()), int(d.max()), n))
    if any(n == w or (w.endswith('*') and n.startswith(w[:-1])) for w in want): rows.append(np.hstack([a[i], b[i], np.repeat(np.minimum(255, d * 3).astype(np.uint8)[..., None], 3, 2)]))
print('mean over all', round(float(np.mean([w[0] for w in worst])), 2))
for w in sorted(worst, reverse=True)[:14]: print('%.2f mean, %d px over 60, worst %d  %s' % w)
print('most over 60:', sorted([(w[1], w[3]) for w in worst], reverse=True)[:8])
if rows: Image.fromarray(np.vstack(rows)).save(sys.argv[4])
