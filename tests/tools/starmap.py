# usage: starmap.py OUT.ppm SAVE... -> side-by-side star maps (homeworlds red)
import sys, struct
R = 102
def stars(path):
    b = open(path,'rb').read(); H = 64
    players, n, neb = b[H], b[H+12], b[H+34]
    pos = H + 35 + neb*36 + players*15 + players
    out = []
    for i in range(n):
        r = b[pos+i*R:pos+(i+1)*R]
        x, y = struct.unpack('<HH', r[12:16])
        out.append((x, y, r[43] != 6))
    return out
maps = [stars(p) for p in sys.argv[2:]]
W, Hh, cols = 400, 340, 4
rows = (len(maps) + cols - 1) // cols
img = [[(20,20,30)] * (W*cols) for _ in range(Hh*rows)]
for k, m in enumerate(maps):
    ox, oy = (k % cols) * W, (k // cols) * Hh
    for yy in range(Hh):
        img[oy+yy][ox] = (90,90,90)
    for x, y, home in m:
        c = (255,60,60) if home else (240,240,200)
        for dx in range(-2, 3):
            for dy in range(-2, 3):
                px, py = ox + x + dx, oy + y + dy
                if 0 <= px < W*cols and 0 <= py < Hh*rows and abs(dx)+abs(dy) <= 3:
                    img[py][px] = c
with open(sys.argv[1], 'wb') as f:
    f.write(b'P6 %d %d 255\n' % (W*cols, Hh*rows))
    for row in img:
        f.write(bytes(v for p in row for v in p))
