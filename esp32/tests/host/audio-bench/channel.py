"""A phone speaker playing into the puck's microphone, about 10-20 cm apart, in a room.
Not a real recording: a model of the parts that hurt data-over-sound most. The phone speaker has almost
nothing below ~400 Hz and rolls off above speaker_hi (default 8 kHz, gently); the room adds echo (reverb ~0.25 s, drr_db quieter than the direct sound at this short distance); the two clocks run
at slightly different speeds; and there is background noise. snr_db sets how loud the noise is."""
import numpy as np
from scipy import signal

def channel(x, fs, snr_db=20.0, rt60=0.25, drift_ppm=60.0, seed=1, speaker_hi=None, drr_db=8.0):
    rng = np.random.default_rng(seed)
    x = np.asarray(x, dtype=np.float64)
    x = x / (np.max(np.abs(x)) + 1e-9) * 0.5
    nyq = fs / 2
    hi = min(speaker_hi or 8000.0, nyq * 0.95)
    b, a = signal.butter(4, 400 / nyq, btype='high')                     # phone speaker: no bass,
    y = signal.lfilter(b, a, x)
    b, a = signal.butter(2, hi / nyq)                                      # and a soft top end
    y = signal.lfilter(b, a, y)
    n = int(rt60 * fs)                                                     # room echo
    t = np.arange(n) / fs
    ir = rng.standard_normal(n) * np.exp(-6.9 * t / rt60)
    ir *= np.sqrt(10 ** (-drr_db / 10) / np.sum(ir ** 2))                # the room's echo, drr_db below the direct sound
    ir[0] = 1.0
    if n > int(0.004 * fs): ir[int(0.004 * fs)] += 0.4                                             # one strong reflection (the table)
    y = signal.fftconvolve(y, ir)[: len(y) + n]
    if drift_ppm:                                                          # the two clocks differ
        m = int(round(len(y) * (1 + drift_ppm * 1e-6)))
        y = signal.resample(y, m)
    p = np.mean(y ** 2)
    noise = rng.standard_normal(len(y))
    b2, a2 = signal.butter(1, 2000 / nyq)                                  # more noise low down, like a room
    noise = signal.lfilter(b2, a2, noise) + 0.3 * noise
    noise *= np.sqrt(p / (np.mean(noise ** 2) * 10 ** (snr_db / 10)))
    y = y + noise
    lead = rng.standard_normal(int(0.3 * fs)) * np.sqrt(np.mean(noise ** 2))   # some room sound before
    y = np.concatenate([lead, y, lead])
    y = y / (np.max(np.abs(y)) + 1e-9) * 0.7
    return y
