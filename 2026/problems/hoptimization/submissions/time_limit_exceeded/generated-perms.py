#!/usr/bin/env python3
# Note: This code was generated via Gemini.

import sys
from itertools import permutations

def main():
    data = sys.stdin.buffer.read().split()
    k = int(data[0])
    n = int(data[1])
    trip = data[2:2 + n]

    ids, names = {}, []
    w = [[0] * k for _ in range(k)]
    prev = -1
    for tok in trip:
        cur = ids.get(tok)
        if cur is None:
            cur = ids[tok] = len(names)
            names.append(tok.decode())
        if prev >= 0 and prev != cur:
            w[prev][cur] += 1
            w[cur][prev] += 1
        prev = cur

    z = 1
    while len(names) < k:
        l = chr(ord('a') + z - 1)
        c = f"filler{l}"
        z += 1
        if c not in ids:
            ids[c] = len(names); names.append(c)

    pairs = [(a, b, w[a][b]) for a in range(k) for b in range(a + 1, k) if w[a][b]]
    best = min(permutations(range(k)),
               key=lambda p: sum(c * abs(p.index(a) - p.index(b)) for a, b, c in pairs))
    print(" ".join(names[i] for i in best))

main()

