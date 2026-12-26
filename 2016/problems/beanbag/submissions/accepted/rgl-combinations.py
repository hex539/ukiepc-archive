#!/usr/bin/env python
from itertools import combinations,chain

types = int(raw_input())
need = map(int,raw_input().split())

farmers = map(lambda x: set(map(int,raw_input().split())[1:]), range(int(raw_input())))

total = sum(need)

def powerset(iterable):
    s = list(iterable)
    return chain.from_iterable(combinations(s, r) for r in range(len(s)+1))

res = 0
for c in powerset(range(1,types+1)):
    got = set(c)
    value = total - sum([need[x-1] for x in got])
    if value <= res:
        continue

    ok = True
    for i in farmers:
        ok = ok and len(got & i) > 0
    if ok:
        res = value

print res
