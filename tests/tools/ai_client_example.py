#!/usr/bin/env python3
"""AI-09 example external AI: drives 1oom_cmdline through its text interface.

usage: ai_client_example.py BINARY TURNS [extra 1oom options, e.g. -new 432:0:0:7:1 -user DIR]

Protocol: the game prints a prompt that ends in "> " (no newline). The main prompt looks like
"Emperor | 2301 | Planet > "; anything else is a question (research choice, battle, ...).
"state" prints one record per line (key=value fields) and ends with "end".
This client explores: every turn it sends each fleet in orbit of its own planets to the nearest
unexplored star nobody is heading to, then ends the turn. Questions get a default answer.
"""
import math, os, re, subprocess, sys

TRACE = os.environ.get('TRACE')

MAIN = re.compile(r'\| (\d+) \| [^|]* > $')


def read_prompt(proc):
    buf = b''
    while not buf.endswith(b'> '):
        c = proc.stdout.read(1)
        if not c:
            raise EOFError(buf.decode('latin1')[-300:])
        buf += c
    if TRACE:
        sys.stderr.write(buf.decode('latin1'))
    return buf.decode('latin1')


def send(proc, line):
    if TRACE:
        sys.stderr.write(line + '\n')
    proc.stdin.write((line + '\n').encode())
    proc.stdin.flush()
    return read_prompt(proc)


def answer_questions(proc, text):
    """keep answering until the main prompt shows up"""
    while not MAIN.search(text):
        block = text.rsplit('\n\n', 1)[-1]  # the last question and its options
        opts = re.findall(r'^\s+(\w+)\) ', block, re.M)
        pick = next((o for o in ('A', 'Y', '1') if o in opts), opts[0] if opts else 'y')
        text = send(proc, pick)
    return text


def parse_state(text):
    recs = []
    for line in text.splitlines():
        f = line.split()
        if not f or '=' not in line:
            continue
        rec = {'kind': f[0]}
        for kv in f[1:]:
            if '=' in kv:
                k, v = kv.split('=', 1)
                rec[k] = v
        recs.append(rec)
    return recs


def main():
    binary, turns, extra = sys.argv[1], int(sys.argv[2]), sys.argv[3:]
    proc = subprocess.Popen([binary] + extra, stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL)
    text = answer_questions(proc, read_prompt(proc))
    for _ in range(turns):
        recs = parse_state(send(proc, 'state'))
        game = next(r for r in recs if r['kind'] == 'game')
        me = game['player']
        planets = {r['id']: r for r in recs if r['kind'] == 'planet'}
        targeted = {r.get('dest') for r in recs if r['kind'] == 'fleet' and r['owner'] == me}
        unexplored = [p for p in planets.values() if p['explored'] == '0' and p['id'] not in targeted]
        for o in recs:
            if o['kind'] != 'orbit' or o['owner'] != me or planets[o['planet']].get('owner') != me or not unexplored:
                continue
            home = planets[o['planet']]
            hx, hy = int(home['x']), int(home['y'])
            unexplored.sort(key=lambda p: math.hypot(int(p['x']) - hx, int(p['y']) - hy))
            target = unexplored.pop(0)
            text = answer_questions(proc, send(proc, 'g %s' % o['planet']))
            text = answer_questions(proc, send(proc, 'fs %s' % target['id']))
        text = answer_questions(proc, send(proc, 'n'))
    recs = parse_state(send(proc, 'state'))
    game = next(r for r in recs if r['kind'] == 'game')
    me = game['player']
    explored = sum(1 for r in recs if r['kind'] == 'planet' and r['explored'] == '1')
    owned = sum(1 for r in recs if r['kind'] == 'planet' and r.get('owner') == me)
    print('year %s: explored %d stars, own %d planets' % (game['year'], explored, owned))
    proc.stdin.write(b'quit\ny\n')
    proc.stdin.flush()
    proc.wait(timeout=60)


if __name__ == '__main__':
    main()
