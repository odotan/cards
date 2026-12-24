"""Quiet's profiles through the modelled phone-to-puck path, received at the puck microphone's 24 kHz.
python bench_quiet.py <quiet_tool> <quiet-profiles.json>"""
import sys, subprocess, numpy as np, os
from scipy import signal
from channel import channel
tool, prof = sys.argv[1], sys.argv[2]
DATA = np.random.default_rng(7).integers(0, 256, 1200, dtype=np.uint8).tobytes()
open('/tmp/qb.bin', 'wb').write(DATA)
for name, fl, hi in (('audible', 25, 8000), ('audible-7k-channel-0', 200, 14000), ('audible-7k-channel-0', 100, 14000)):
    subprocess.run([tool, 'tx', prof, name, '48000', str(fl), '/tmp/qb.bin', '/tmp/qb.f32'], capture_output=True)
    x = np.fromfile('/tmp/qb.f32', dtype=np.float32)
    secs = len(x) / 48000
    for snr in (30, 20, 12):
        for rt in (0.1, 0.25):
            y = channel(x, 48000, snr_db=snr, rt60=rt, speaker_hi=hi)
            y24 = signal.resample_poly(y, 1, 2).astype(np.float32)      # the puck listens at 24 kHz
            y24.tofile('/tmp/qr.f32')
            out = subprocess.run([tool, 'rx', prof, name, '24000', '/tmp/qr.f32'], capture_output=True, text=True).stdout.split('\n')
            got = {int(l.split()[0]) for l in out if l.strip()}
            total = -(-len(DATA) // (fl - 4))
            print(f'{name:22s} {fl:3d} B frames  SNR {snr:2d} dB echo {rt:.2f} s  {secs:5.1f} s  {len(DATA)/secs:5.0f} B/s  {len(got):3d} of {total} frames')
