"""puck stream through the same three rooms as bench.py."""
import numpy as np
from scipy import signal
from channel import channel
import pstream
from bench import ROOMS, DATA
x, count = pstream.encode(DATA, rate=48000)
secs = len(x) / 48000
for room, (snr, drr) in ROOMS.items():
    for seed in (1, 2):
        y = channel(x, 48000, snr_db=snr, drr_db=drr, rt60=0.25, drift_ppm=60, speaker_hi=12000, seed=seed)
        y24 = signal.resample_poly(y, 1, 2)
        got = pstream.decode(y24)
        ok = sum(1 for i, (c, d) in got.items() if d[:len(DATA[i*96:(i+1)*96])] == DATA[i*96:(i+1)*96])
        print(f'puck stream  {secs:5.1f}s  {room:10s} seed {seed}  {ok:2d} of {count} blocks  {ok*96/secs:5.0f} B/s useful')
