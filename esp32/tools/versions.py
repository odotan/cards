#!/usr/bin/env python3
"""versions.py - writes release/versions.json: every puck version in release/, newest first, with its date,
the first line of its change log entry and its SHA-256, for the update page's list of downloads (flash/index.html)."""
import json, os, re, sys
P = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(__file__), '..')
rel = os.path.join(P, 'release')
log = open(os.path.join(P, 'CHANGELOG.md')).read()
notes = {}
for m in re.finditer(r'^## v(\d+\.\d+\.\d+) \(([^)]*)\)[^\n]*\n(.*?)(?=^## |\Z)', log, re.S | re.M):
    body = re.sub(r'\s+', ' ', m.group(3)).strip()
    first = re.sub(r'^- ', '', body.split(' - ')[0]) if body else ''
    first = re.split(r'(?<=[.!?])\s', first)[0][:160]
    notes[m.group(1).split('.')[-1]] = (m.group(2), first)   # by the last number: 1.0.318 on and on became 1.1.N (Ofir 03:47)
out = []
for f in os.listdir(rel):
    m = re.fullmatch(r'puck-v(\d+\.\d+\.\d+)\.bin', f)
    if not m: continue
    v = m.group(1)
    try: sha = open(os.path.join(rel, f + '.sha256')).read().split()[0]
    except OSError: continue
    date, what = notes.get(v.split('.')[-1], ('', ''))
    out.append({'version': v, 'file': f, 'sha256': sha, 'date': date, 'what': what})
out.sort(key=lambda e: [int(x) for x in e['version'].split('.')[2:]], reverse=True)
json.dump(out, open(os.path.join(rel, 'versions.json'), 'w'), indent=0, ensure_ascii=False)
print(len(out), 'versions')
