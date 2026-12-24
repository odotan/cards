"""puck stream: a nonstop sound modem for phone -> puck, written to be ported to C (puck) and JavaScript (app).

No start or end tones. The sound is one unbroken run of blocks. Each block:
  2 sync symbols (a fixed tone pattern the puck uses to find the block and its timing)
  then 30 data symbols carrying 133 bytes: stream id (1), block number (2), block count (2),
  96 bytes of data, and 32 Reed-Solomon bytes that repair up to 16 damaged bytes.
Every block carries its own number, so the puck keeps whatever arrives, in any order, and can say
which numbers it still needs.

A symbol is 640 samples at 24 kHz (26.7 ms): 512 samples are read, the first 128 are a guard where the
echo of the last symbol dies down. In each symbol, 12 groups of 8 possible tones each send 3 bits
(36 bits a symbol), between 1.5 and 10.5 kHz, 46.875 Hz apart, the same spacing ggwave uses. Odd and
even symbols use tones one step apart, so an echo of the last symbol lands where nothing is being read.
"""
import numpy as np
from reedsolo import RSCodec

RATE = 24000          # the puck listens at 24 kHz; the phone may play at 48 kHz (same tones)
N, GUARD = 512, 128   # read length and guard, in samples at RATE
SYM = N + GUARD
DF = RATE / N         # 46.875 Hz
BIN0 = 32             # 1500 Hz
GROUPS, TONES = 12, 8
DATA_BYTES, PARITY = 96, 32
HEAD = 5
BLOCK_BYTES = HEAD + DATA_BYTES + PARITY          # 133
DATA_SYMS = -(-BLOCK_BYTES * 8 // (GROUPS * 3))   # 30
SYNC = [[0, 7] * 6, [7, 0] * 6]                   # tone per group for the two sync symbols
rs = RSCodec(PARITY)

def tone_bin(group, tone, parity):
    return BIN0 + group * TONES * 2 + tone * 2 + parity

def symbol_wave(tones, k, rate):
    n = SYM * rate // RATE
    t = np.arange(n) / rate
    w = np.zeros(n)
    for g, tone in enumerate(tones):
        f = tone_bin(g, tone, k % 2) * DF
        w += np.sin(2 * np.pi * f * t + g * 1.7)                  # spread the phases, keep the peaks down
    ramp = int(0.002 * rate)                                       # soft edges: no clicks between symbols
    env = np.ones(n); env[:ramp] = np.linspace(0, 1, ramp); env[-ramp:] = np.linspace(1, 0, ramp)
    return w * env / GROUPS

def block_bytes(stream, index, count, data):
    head = bytes([stream, index >> 8, index & 255, count >> 8, count & 255])
    return bytes(rs.encode(head + data.ljust(DATA_BYTES, b'\0')))

def bits_to_tones(b):
    bits = ''.join(f'{x:08b}' for x in b).ljust(DATA_SYMS * GROUPS * 3, '0')
    v = [int(bits[i:i + 3], 2) for i in range(0, len(bits), 3)]
    return [v[i:i + GROUPS] for i in range(0, len(v), GROUPS)]

def encode(data, stream=1, rate=48000, rounds=1, order=None):
    """the whole sound for data, as blocks back to back; order picks which blocks (for resending)"""
    count = -(-len(data) // DATA_BYTES)
    order = list(range(count)) * rounds if order is None else order
    out, k = [], 0
    for i in order:
        syms = SYNC + bits_to_tones(block_bytes(stream, i, count, data[i * DATA_BYTES:(i + 1) * DATA_BYTES]))
        for s in syms:
            out.append(symbol_wave(s, k, rate)); k += 1
    return np.concatenate(out), count

def _energy(x, at, parity):
    seg = x[at + GUARD: at + SYM]
    if len(seg) < N: return None
    spec = np.abs(np.fft.rfft(seg * np.hanning(N)))
    idx = np.array([[tone_bin(g, t, parity) for t in range(TONES)] for g in range(GROUPS)])
    return spec[idx]                                               # GROUPS x TONES

def _sync_score(x, at):
    s = 0.0
    for j in range(2):
        for p in (0, 1):                                           # the block may start on an odd or even symbol
            pass
    best = 0
    for p in (0, 1):
        tot = 0.0
        for j in range(2):
            e = _energy(x, at + j * SYM, (p + j) % 2)
            if e is None: return 0, 0
            e = e / (e.sum(axis=1, keepdims=True) + 1e-12)
            tot += sum(e[g, SYNC[j][g]] for g in range(GROUPS))
        if tot > best: best, bp = tot, p
    return best / (2 * GROUPS), bp

def decode(x):
    """x: samples at RATE. Returns {block number: data} for each block that checks out."""
    got, at, step = {}, 0, 32
    while at + (2 + DATA_SYMS) * SYM <= len(x):
        sc, p = _sync_score(x, at)
        if sc < 0.55: at += step; continue
        best = (sc, at, p)                                         # refine the timing round here
        for d in range(-step, step + 1, 8):
            s2, p2 = _sync_score(x, at + d)
            if s2 > best[0]: best = (s2, at + d, p2)
        _, at, p = best
        tones = []
        for j in range(DATA_SYMS):
            e = _energy(x, at + (2 + j) * SYM, (p + 2 + j) % 2)
            tones += list(np.argmax(e, axis=1))
        bits = ''.join(f'{t:03b}' for t in tones)[:BLOCK_BYTES * 8]
        raw = bytes(int(bits[i:i + 8], 2) for i in range(0, len(bits), 8))
        try:
            msg = bytes(rs.decode(raw)[0])
            idx, cnt = msg[1] << 8 | msg[2], msg[3] << 8 | msg[4]
            got[idx] = (cnt, msg[HEAD:])
            at += (2 + DATA_SYMS) * SYM - step                      # the next block should start right here
        except Exception:
            at += step
    return got
