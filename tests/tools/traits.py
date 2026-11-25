# usage: python3 -I traits.py SAVE...  -> per-save trait stats and rule checks (PLN-01)
import sys, struct
NAMES = ["VOLCANIC","HEAVY_GRAVITY","LOW_GRAVITY","MINERAL_VEINS","UNUSUAL_BIOSPHERE","ANCIENT_RUINS","MAGNETIC_ANOMALY",
         "UNSTABLE_GEOLOGY","TOXIC_OCEANS","TEMPERATE_POCKET","NATURAL_FORTRESS","DENSE_RINGS","CRYSTALLINE"]
FORBID = [(0,2),(1,2),(9,8),(4,8)]
R = 102
def planets(path):
    b = open(path,'rb').read()
    H = 64
    players, stars = b[H], b[H+12]
    neb = b[H+34]
    pos = H + 35 + neb*36 + players*15 + players
    out = []
    for i in range(stars):
        r = b[pos+i*R:pos+(i+1)*R]
        name = r[:12].split(b'\0')[0].decode('latin1')
        maxpop1 = struct.unpack('<h', r[20:22])[0]
        typ, special, owner = r[26], r[30], r[43]
        traits = struct.unpack('<H', r[97:99])[0]
        out.append(dict(i=i, name=name, type=typ, special=special, owner=owner, maxpop1=maxpop1, traits=traits, rev=r[99]))
    return b, out
tot_h = tot_t = 0; bad = []
for path in sys.argv[1:]:
    b, ps = planets(path)
    for p in ps:
        if not p['name'].isprintable() or not p['name']:
            bad.append((path, 'bad record name', p['name'])); break
        if p['type'] != 0: tot_h += 1
        if p['traits']:
            tot_t += 1
            bits = [k for k in range(13) if p['traits'] >> k & 1]
            if len(bits) > 2: bad.append((path, p['name'], 'more than 2 traits'))
            for a, c in FORBID:
                if a in bits and c in bits: bad.append((path, p['name'], 'forbidden pair', NAMES[a], NAMES[c]))
            if p['type'] == 0: bad.append((path, p['name'], 'trait on uninhabitable'))
            if p['special'] == 6: bad.append((path, p['name'], 'trait on Orion'))
            if len(sys.argv) == 2: print(p['name'], 'type', p['type'], 'owner', p['owner'], [NAMES[k] for k in bits])
print('habitable planets:', tot_h, 'with traits:', tot_t, '(%.1f%%)' % (100.0 * tot_t / max(tot_h, 1)))
print('violations:', bad if bad else 'none')
