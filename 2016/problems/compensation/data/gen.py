#!/usr/bin/env python

from random import randint

n = 90
m = 10**5 # randint(n,100000)
print n,m

for i in range(m):
  s = (i % (n-1)) + 1
  if i % 2 == 0:
    s = 1
  t = randint(0,86399)
  p = randint(t,min(t+2000,86399))
  d = 1
  print s,t,p,d
