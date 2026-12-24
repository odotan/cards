"""Sends the same 1200 bytes through the modelled phone-to-puck sound path (channel.py) with each library and
counts what arrives.   python bench.py <quiet_tool> <quiet-profiles.json>
Rooms: 'quiet room' = noise 25 dB below the sound, echo 12 dB below; 'normal' = 18 and 8; 'hard' = 12 and 4."""
import io, sys, subprocess, logging, numpy as np
from scipy import signal
from channel import channel
logging.disable(logging.CRITICAL)
import amodem.common as _ac                      # amodem 1.16 uses numpy's old tostring
_ac.dumps = lambda sym: (np.asarray(sym).real * _ac.scaling).astype('int16').tobytes()
import ggwave; ggwave.disableLog()
DATA = np.random.default_rng(7).integers(0, 256, 1200, dtype=np.uint8).tobytes()
ROOMS = {'quiet room': (25, 12), 'normal': (18, 8), 'hard': (12, 4)}

def path(x, fs, room):
    snr, drr = ROOMS[room]
    return channel(x, fs, snr_db=snr, drr_db=drr, rt60=0.25, drift_ppm=60, speaker_hi=12000)

def amodem_try(kbps, room):
    from amodem import main as am, config as ac
    cfg = ac.bitrates[kbps]
    tx = io.BytesIO(); am.send(cfg, io.BytesIO(DATA), tx)
    x = np.frombuffer(tx.getvalue(), dtype=np.int16).astype(float)
    y = path(x, cfg.Fs, room)
    rx = io.BytesIO()
    try: am.recv(cfg, io.BytesIO((y * 32767).astype(np.int16).tobytes()), rx)
    except Exception: pass
    got = rx.getvalue()
    return len(x) / cfg.Fs, (len(DATA) if got == DATA else 0), 'all' if got == DATA else 'none (it stops at the first error)'

def ggwave_try(proto, room):
    fs = 48000; pieces = [DATA[i:i + 120] for i in range(0, len(DATA), 120)]
    audio = []
    for i, p in enumerate(pieces):
        w = np.frombuffer(ggwave.encode(bytes([0xC4, 1, i, len(pieces)]) + p, protocolId=proto, volume=50), dtype=np.float32)
        audio += [w, np.zeros(int(0.25 * fs), np.float32)]
    x = np.concatenate(audio)
    y = path(x, fs, room).astype(np.float32)
    inst = ggwave.init(); got = {}
    for k in range(0, len(y), 1024):
        r = ggwave.decode(inst, y[k:k + 1024].tobytes())
        if r and len(r) > 4 and r[0] == 0xC4: got[r[2]] = r[4:]
    ggwave.free(inst)
    return len(x) / fs, sum(len(v) for v in got.values()), f'{len(got)} of {len(pieces)} parts'

def quiet_try(tool, prof, name, fl, room):
    open('/tmp/qb.bin', 'wb').write(DATA)
    subprocess.run([tool, 'tx', prof, name, '48000', str(fl), '/tmp/qb.bin', '/tmp/qb.f32'], capture_output=True)
    x = np.fromfile('/tmp/qb.f32', dtype=np.float32)
    y = signal.resample_poly(path(x, 48000, room), 1, 2).astype(np.float32)   # the puck listens at 24 kHz
    y.tofile('/tmp/qr.f32')
    out = subprocess.run([tool, 'rx', prof, name, '24000', '/tmp/qr.f32'], capture_output=True, text=True).stdout
    got = {int(l.split()[0]) for l in out.split('\n') if l.strip()}
    total = -(-len(DATA) // (fl - 4))
    return len(x) / 48000, len(got) * (fl - 4), f'{len(got)} of {total} parts'

if __name__ == '__main__':
    tool, prof = sys.argv[1], sys.argv[2]
    tests = [('ggwave Audible Fast (now)', lambda r: ggwave_try(1, r)), ('ggwave Audible Fastest', lambda r: ggwave_try(2, r)),
             ('Quiet audible (GMSK)', lambda r: quiet_try(tool, prof, 'audible', 25, r)),
             ('Quiet audible-7k (OFDM)', lambda r: quiet_try(tool, prof, 'audible-7k-channel-0', 100, r))]
    tests += [(f'amodem {k} kbit/s', (lambda k: lambda r: amodem_try(k, r))(k)) for k in (1, 2, 4, 8)]
    print(f'{"":26s} {"sound":>7s}  {"room":10s} {"arrived":>8s}  {"useful speed":>12s}  parts')
    for name, fn in tests:
        for room in ROOMS:
            secs, got, note = fn(room)
            print(f'{name:26s} {secs:6.1f}s  {room:10s} {got:6d} B  {got/secs:8.0f} B/s  {note}')
