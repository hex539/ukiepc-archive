#!/usr/bin/env python
from sys import exit

magic = 1825
limit = 100
longest = 0

n = int(raw_input())
planets = []
for i in range(n):
    h,a,b = map(int, raw_input().split())
    longest = max(longest, h)
    planets += [(h,a,b)]

have = 0
for i in range(magic * longest):
    k = True
    for j in planets:
        t,a,b = i % j[0], j[1], j[2]
        if a < t < b or b <= a < t or t < b <= a:
            k = False
            break
    if k:
        print i
        exit(0)

print 'impossible'
