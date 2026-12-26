#!/usr/bin/env python
from sys import exit

magic = 1825
limit = 100
longest = 0

updates = [0 for i in range(magic * limit)]

n = int(raw_input())
for i in range(n):
    h,a,b = map(int, raw_input().split())
    longest = max(longest, h)

    for j in range(a+1 if a<b else a+1-h, magic*limit, h):
        updates[max(j,0)] += 1
    for j in range(b, magic*limit, h):
        updates[max(j,0)] -= 1

have = 0
for i in range(magic * longest):
    have += updates[i]
    if have == 0:
        print i
        exit(0)

print 'impossible'
