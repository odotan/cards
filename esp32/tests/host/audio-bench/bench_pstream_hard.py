"""puck stream past the rooms in bench.py: louder noise, more echo, clocks further apart."""
import numpy as np
from scipy import signal
from channel import channel
import pstream
from bench import DATA
x, count = pstream.encode(DATA, rate=48000)
secs = len(x) / 48000
for snr, drr, ppm in ((8, 2, 60), (6, 0, 60), (4, 0, 60), (12, 4, 200), (12, 4, 500), (3, -2, 100)):
    oks = []
    for seed in (1, 2, 3):
        y = channel(x, 48000, snr_db=snr, drr_db=drr, rt60=0.25, drift_ppm=ppm, speaker_hi=12000, seed=seed)
        got = pstream.decode(signal.resample_poly(y, 1, 2))
        oks.append(sum(1 for i, (c, d) in got.items() if d[:len(DATA[i*96:(i+1)*96])] == DATA[i*96:(i+1)*96]))
    print(f'noise {snr:2d} dB below, echo {drr:2d} dB below, clocks {ppm:3d} ppm apart: {oks} of {count} blocks')
