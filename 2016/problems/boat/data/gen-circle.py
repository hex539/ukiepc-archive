#!/usr/bin/env python
from math import cos,sin,pi

r = 100000
area = pi*r**2
n = 500

print area / 7127
print n

for i in range(n):
    a = float(i)/n * 2*pi
    print '%.8f %.8f' % (r*cos(a), r*sin(a) / 2.0)
