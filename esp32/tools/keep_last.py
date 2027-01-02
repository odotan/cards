#!/usr/bin/env python3
"""keep_last.py FOLDER [COMMIT]: of the device files (.bin) in FOLDER, only the newest KEEP versions for the device stay (by FOLDER's versions.json, or without one by the files themselves), and
each file that a latest-NAME.json or the cable needs. The others leave the folder, and their sums stay beside where they were.
With COMMIT, a full commit that still has them all, versions.json in FOLDER first learns for each one that it is in the history there
(install/index.html links to it). It removes nothing that versions.json or that commit doesn't have."""
import glob, hashlib, json, os, re, subprocess, sys
KEEP = 1
at = sys.argv[1].rstrip('/') + '/'; commit = sys.argv[2] if len(sys.argv) > 2 else ''
if commit and not re.fullmatch(r'[0-9a-f]{40}', commit): sys.exit('a commit is 40 hex digits')
number = lambda f: tuple(map(int, re.search(r'-v?(\d+)\.(\d+)\.(\d+)\.bin', f).groups()))
here = sorted(os.path.basename(f) for f in glob.glob(at + '*.bin'))
ours = sorted((f for f in here if re.match('jonemo-(jc3636w518-|big-v)', f)), key=number, reverse=True)   # big: what the device was called up to 1.1.678
if os.path.exists(at + 'versions.json'): ours = [e['file'] for e in json.load(open(at + 'versions.json')) if e.get('board') in ('jc3636w518', 'big')]   # newest first
stay = set(ours[:KEEP]) | {f for f in here if f.startswith('jonemo-cable-')}
for note in glob.glob(at + 'latest-*.json') + glob.glob(at + 'next-*.json'): stay.add(json.load(open(note))['file'])
go = [f for f in here if f not in stay]
if commit and go:
    tree = subprocess.run(['git', '-C', at, 'ls-tree', commit, './'], capture_output=True, text=True, check=True).stdout
    there = {l.split('\t')[1].split('/')[-1]: l.split()[2] for l in tree.splitlines()}
    for f in go:
        b = open(at + f, 'rb').read()
        if there.get(f) != hashlib.sha1(b'blob %d\0' % len(b) + b).hexdigest(): sys.exit(f + ' is not in ' + commit + ' as it is here: nothing was removed')
    listed = open(at + 'versions.json').read()
    def learns(m):
        e = json.loads(m[0])
        return m[0] if e['file'] not in go or 'commit' in e else re.sub(r'(\n\s*)("file": "[^"]*",)', r'\1\2\1"commit": "' + commit + '",', m[0], count=1)
    told = re.sub(r'\{[^{}]*\}', learns, listed); json.loads(told); open(at + 'versions.json', 'w').write(told)
for f in go: os.remove(at + f)
print(len(stay), 'stay,', len(go), 'went')
