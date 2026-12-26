#!/usr/bin/env python
from math import pi

def rp(i):
  l = raw_input().split()
  return (float(l[1]), int(l[0]))

t = float(raw_input())
n = int(raw_input())

res = 0
have = 0
for r in sorted(map(rp, range(n))):
  lef = 0 ; rad = (2**30)
  while rad > 0:
    mid = lef + rad
    if mid <= r[1] and 2*pi*(have+r[0]*mid) <= t:
      lef = mid
    rad /= 2
  have += r[0] * lef
  res += lef

print res
