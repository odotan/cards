"""A round QR screen for the puck: the code in dark blue on the light blue of the app, a 4-module quiet zone,
then decorative dots out to a circle so the whole thing reads as a round disc. Checks that standard readers
(zxing-cpp, which the app uses, and OpenCV) still read it, as drawn, blurred and at half size.
python qr_round.py   (uses the qrcode package to make the module pattern)"""
import sys, numpy as np, cv2, zxingcpp, qrcode
NAVY = (0x40, 0x28, 0x1C); LIGHT = (0xEA, 0xD3, 0xC8)       # BGR
def modules(text, maxver=14):
    q = qrcode.QRCode(error_correction=qrcode.constants.ERROR_CORRECT_L, border=0, box_size=1)
    q.add_data(text); q.make(fit=True)
    return np.array(q.get_matrix(), dtype=bool)
def screen(text, disc_r=176, deco=True, seed=1, px=254, density=0.45, gap=4):
    m = modules(text); n = m.shape[0]
    cell = px // (n + 8); off = (360 - cell * n) // 2
    img = np.zeros((360, 360, 3), np.uint8); img[:] = NAVY
    yy, xx = np.mgrid[0:360, 0:360]
    inside = (xx - 180) ** 2 + (yy - 180) ** 2 <= disc_r ** 2
    img[inside] = LIGHT
    rng = np.random.default_rng(seed)
    # module grid continued outward
    k0 = -((off) // cell) - 1; k1 = (360 - off) // cell + 1
    for gy in range(k0, k1):
        for gx in range(k0, k1):
            x0, y0 = off + gx * cell, off + gy * cell
            cx, cy = x0 + cell / 2 - 180, y0 + cell / 2 - 180
            if 0 <= gx < n and 0 <= gy < n:
                on = m[gy, gx]
            elif deco and (gx < -gap or gx >= n + gap or gy < -gap or gy >= n + gap) and cx * cx + cy * cy < (disc_r - cell * 1.5) ** 2:
                on = rng.random() < density
            else:
                on = False
            if on: img[max(0, y0):y0 + cell, max(0, x0):x0 + cell] = NAVY
    mask = (xx - 180) ** 2 + (yy - 180) ** 2 > 180 ** 2
    img[mask] = 0
    return img, n, cell
def reads(img, want):
    views = {'drawn': img, 'blur': cv2.GaussianBlur(img, (0, 0), 1.5),
             'half': cv2.resize(img, (180, 180), interpolation=cv2.INTER_AREA),
             'blur+half': cv2.resize(cv2.GaussianBlur(img, (0, 0), 1.5), (180, 180), interpolation=cv2.INTER_AREA),
             'dim': (img * 0.55 + 20).astype(np.uint8)}
    out = {}
    for k, v in views.items():
        z = any(r.text == want for r in zxingcpp.read_barcodes(v))
        o = cv2.QRCodeDetector().detectAndDecode(v)[0] == want
        out[k] = (z, o)
    return out
if __name__ == '__main__':
    tests = {'lock': 'CARDS:KEY1:5YOVPDYWQGVWCLZGIFCU6SPJJ7NJG342QBSAATYOR3JDL457J5JQ====',
             'part': 'CARDS:PART:ABCD:1:2:' + 'Q' * 300}
    for name, t in tests.items():
        for label, kw in (('square, light', dict(deco=False)), ('round, dots', dict(deco=True)), ('round, dots, gap 3', dict(deco=True, gap=3))):
            res = {}
            for seed in range(5):
                img, n, cell = screen(t, seed=seed, **kw)
                if seed == 0: cv2.imwrite(f'/tmp/qr-{name}-{label.replace(", ", "-").replace(" ", "")}.png', img)
                for k, (z, o) in reads(img, t).items():
                    a = res.setdefault(k, [0, 0]); a[0] += z; a[1] += o
            print(f'{name:5s} {label:18s} {n} modules, {cell} px: ' + '  '.join(f'{k} zxing {a[0]}/5 opencv {a[1]}/5' for k, a in res.items()))
