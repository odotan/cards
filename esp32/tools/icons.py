"""Two plain line icons for the Rotation screen, turn left and turn right: three quarters of a circle with an
arrowhead, in the same line style as the app's icons. Alpha only, tinted on screen.
python tools/icons.py > main/icons.c   (needs: numpy, opencv-python-headless)"""
import numpy as np, cv2
S, K = 40, 8
def turn(clockwise):
    """three quarters of a circle, open at the top, with an arrowhead at its right-hand end pointing clockwise"""
    m = np.zeros((S * K, S * K), np.uint8); c = S * K / 2; r = S * K * 0.30; w = int(S * K * 0.08)
    a0, a1 = -50, 220                                     # degrees, clockwise from 3 o'clock, as OpenCV draws
    cv2.ellipse(m, (int(c), int(c)), (int(r), int(r)), 0, a0 + 12, a1, 255, w, cv2.LINE_AA)
    t = np.radians(a0); end = np.array([c + r * np.cos(t), c + r * np.sin(t)])
    tang = np.array([-np.sin(t), np.cos(t)])              # the clockwise direction at the end
    rad = np.array([np.cos(t), np.sin(t)]); L = S * K * 0.17
    tip = end + tang * L * 0.9
    pts = np.array([tip, end - tang * L * 0.25 + rad * L * 0.75, end - tang * L * 0.25 - rad * L * 0.75])
    cv2.fillPoly(m, [np.round(pts).astype(np.int32)], 255, cv2.LINE_AA)
    if not clockwise: m = m[:, ::-1].copy()
    return m
print('/* Made by tools/icons.py. Alpha only: tinted on screen. */\n#include "lvgl.h"\n')
for name, cw in (('turn_right', True), ('turn_left', False)):
    a = cv2.resize(turn(cw), (S, S), interpolation=cv2.INTER_AREA)
    cv2.imwrite(f'/tmp/icon-{name}.png', a)
    print(f'static const uint8_t {name}_px[] = {{\n' + ',\n'.join(', '.join(str(v) for v in row) for row in a) + '\n};')
    print(f'const lv_image_dsc_t icon_{name} = {{ .header = {{ .magic = LV_IMAGE_HEADER_MAGIC, .cf = LV_COLOR_FORMAT_A8, .w = {S}, .h = {S}, .stride = {S} }},\n    .data_size = sizeof {name}_px, .data = {name}_px }};\n')
