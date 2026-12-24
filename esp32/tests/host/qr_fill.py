"""How small can the light margin round a puck QR code be, and do decorative dots out to the round edge
hurt reading? Draws the puck's 360x360 screen (light disc, dark-blue modules, black outside the glass),
then shows it to zxing-cpp (the reader inside the app, via zxing-wasm) as a phone camera might see it:
smaller, blurred, tilted, noisy and JPEG-compressed. Each line: how many of 40 such views read exactly.
python qr_fill.py"""
import numpy as np, cv2, zxingcpp, qrcode
NAVY = np.array((0x40, 0x28, 0x1C), np.uint8); LIGHT = np.array((0xEA, 0xD3, 0xC8), np.uint8)   # BGR
def matrix(text, ver=None):
    q = qrcode.QRCode(error_correction=qrcode.constants.ERROR_CORRECT_L, border=0, box_size=1, version=ver)
    q.add_data(text); q.make(fit=ver is None)
    return np.array(q.get_matrix(), dtype=bool)
def screen(m, cell, gap, deco, seed=0, density=0.42):
    n = m.shape[0]; off = (360 - cell * n) // 2
    yy, xx = np.mgrid[0:360, 0:360]; r2 = (xx - 179.5) ** 2 + (yy - 179.5) ** 2
    img = np.empty((360, 360, 3), np.uint8); img[:] = LIGHT
    rng = np.random.default_rng(seed)
    lo = -(off // cell) - 1; hi = (360 - off) // cell + 1
    for gy in range(lo, hi):
        for gx in range(lo, hi):
            if 0 <= gx < n and 0 <= gy < n: on = m[gy, gx]
            elif not deco: on = False
            else:
                ring = min(gx + gap + 1, gy + gap + 1, n + gap - gx, n + gap - gy) <= 0
                cx, cy = off + (gx + .5) * cell - 179.5, off + (gy + .5) * cell - 179.5
                on = ring and cx * cx + cy * cy < (176 - cell) ** 2 and rng.random() < density
            if on:
                y0, x0 = off + gy * cell, off + gx * cell
                img[max(0, y0):max(0, y0 + cell), max(0, x0):max(0, x0 + cell)] = NAVY
    img[r2 > 180 ** 2] = 0
    return img
def camera(img, k):
    r = np.random.default_rng(100 + k)
    scale = r.uniform(0.45, 0.9); blur = r.uniform(0.4, 1.1); tilt = r.uniform(-0.12, 0.12); rot = r.uniform(-25, 25)
    big = cv2.copyMakeBorder(img, 120, 120, 120, 120, cv2.BORDER_CONSTANT, value=(30, 30, 30))
    h, w = big.shape[:2]
    M = cv2.getRotationMatrix2D((w / 2, h / 2), rot, scale)
    v = cv2.warpAffine(big, M, (w, h), borderValue=(30, 30, 30))
    src = np.float32([[0, 0], [w, 0], [w, h], [0, h]]); d = tilt * w
    dst = np.float32([[d, 0], [w - d, d / 2], [w, h], [0, h - d / 2]])
    v = cv2.warpPerspective(v, cv2.getPerspectiveTransform(src, dst), (w, h), borderValue=(30, 30, 30))
    v = cv2.GaussianBlur(v, (0, 0), blur)
    v = np.clip(v.astype(np.float32) * r.uniform(0.6, 1.0) + r.normal(0, 6, v.shape), 0, 255).astype(np.uint8)
    ok, j = cv2.imencode('.jpg', v, [cv2.IMWRITE_JPEG_QUALITY, 70]); return cv2.imdecode(j, 1)
def score(img, want, views=40):
    return sum(any(x.text == want for x in zxingcpp.read_barcodes(camera(img, k))) for k in range(views))
if __name__ == '__main__':
    rng = np.random.default_rng(7)
    b32 = lambda k: ''.join(rng.choice(list('ABCDEFGHIJKLMNOPQRSTUVWXYZ234567'), k))
    watch = 'CARDS:VIEW1:1A2B3C4D' + ''.join(f':{c}.{b32(125)}' for c in ('BTC', 'ETH', 'DOGE', 'LTC', 'DASH'))
    m = matrix(watch); n = m.shape[0]
    print(f'watch key, {len(watch)} characters: {n} modules (version {(n - 17) // 4})')
    for cell in (3,):
        for gap in (1, 2, 4):
            for deco in (False, True):
                if cell * (n + 2 * gap) > 254 and not (cell == 3 and gap <= 2): continue
                img = screen(m, cell, gap, deco)
                cv2.imwrite(f'/tmp/fill-{cell}-{gap}-{int(deco)}.png', img)
                print(f'  {cell} px dots, margin {gap}, {"dots to the edge" if deco else "plain light disc"}: {score(img, watch)}/40')
    m14 = matrix(watch[:640]); print(f'for comparison, version 14 ({m14.shape[0]} modules) at 3 px, margin 4: {score(screen(m14, 3, 4, False), watch[:640])}/40')
