# Reads the puck's QR screens (from qr_screen) with two standard decoders, as drawn and as a phone camera
# might see them: blurred, smaller, and both.   python qr_screen_check.py <dir with .ppm and .txt pairs>
import sys, glob, os, cv2, zxingcpp
ok = bad = 0
for p in sorted(glob.glob(os.path.join(sys.argv[1], '*.ppm'))):
    want = open(p[:-4] + '.txt').read()
    img = cv2.imread(p)
    views = {'as drawn': img, 'blurred': cv2.GaussianBlur(img, (0, 0), 1.5),
             'half size': cv2.resize(img, (180, 180), interpolation=cv2.INTER_AREA),
             'blurred + half': cv2.resize(cv2.GaussianBlur(img, (0, 0), 1.5), (180, 180), interpolation=cv2.INTER_AREA)}
    for name, v in views.items():
        z = [r.text for r in zxingcpp.read_barcodes(v)]
        o, _, _ = cv2.QRCodeDetector().detectAndDecode(v)
        good = want in z
        good2 = o == want
        ok += good + good2; bad += (not good) + (not good2)
        print(f'{os.path.basename(p):28s} {name:15s} zxing {"read" if good else "MISSED"}  opencv {"read" if good2 else "MISSED"}')
print(f'{ok} reads, {bad} missed')
