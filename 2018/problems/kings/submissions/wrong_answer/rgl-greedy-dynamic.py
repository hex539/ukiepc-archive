#!/usr/bin/env python
from heapq import heappush,heappop

n = int(raw_input())
p = sorted([(min(a,b),max(a,b)) for a,b in [map(int, raw_input().split()) for i in range(n)]])

res = 0
x = 1
j = 0
avail = []
pending = p[:]
for y in range(1,n+1):
  while len(avail) == 0 or len(pending) > 0 and pending[0][0] <= y:
    x = pending[0][0]
    while len(pending) > 0 and pending[0][0] == x:
      k = heappop(pending)
      heappush(avail, (k[1], k[0]))
  k = heappop(avail)
  res += abs(k[0]-y) + abs(k[1]-y)

print res
