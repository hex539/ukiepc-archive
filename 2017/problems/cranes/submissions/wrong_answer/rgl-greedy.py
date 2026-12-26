#!/usr/bin/env python
import sys

n = int(raw_input())
cranes = sorted(map(lambda _: map(int, raw_input().split()) + [_], range(n)), key=lambda i: i[1])
res = []

b = int(raw_input())
for b in map(int, raw_input().split()):
    strength = 0
    have = []
    while strength < b:
        best = None
        for i in range(len(cranes)):
            if cranes[i] is not None and \
                cranes[i][0] <= strength and \
                cranes[i][1] > (strength if best is None else cranes[best][1]):
                best = i
        if best is None:
            print 'impossible'
            sys.exit(0)
        strength = max(strength, cranes[best][1])
        have += [cranes[best][2]+1]
        cranes[best] = None
    res += [' '.join(map(str, have))]

print '\n'.join(res)
