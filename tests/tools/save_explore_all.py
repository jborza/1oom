# Mark every planet as explored by player 1 in a 1oom save (for UI screenshots of planet info).
# usage: python3 -I save_explore_all.py IN.bin OUT.bin
import sys
R = 102   # planet record size, see game_save_encode_planet
b = bytearray(open(sys.argv[1], 'rb').read())
H = 64
players, stars, neb = b[H], b[H+12], b[H+34]
pos = H + 35 + neb*36 + players*15 + players
for i in range(stars):
    b[pos + i*R + 83] |= 1      # explored bitvector, player 1
open(sys.argv[2], 'wb').write(b)
