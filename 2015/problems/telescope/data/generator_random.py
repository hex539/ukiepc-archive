#!/usr/bin/env python
import random

n = 97
r = 999
c = 999
print n,r,c

def rb():
    return 0xFFFF * int(random.getrandbits(1))

for i in range(r):
    print ' '.join(map(lambda x: '%04X' % (rb() if n<=min(i+1,r-i,x+1,c-x)*2 else 0), range(c)))
