#!/usr/bin/env python

from random import uniform

n = 21
#randint(10,20)
print n - 1

for i in range(n):
    if i + 1 < n:
        print '%.6f %.6f' % (1000000, uniform(1, 100))
    else:
        print '%.6f' % (uniform(1, 100))

m = 20
#randint(10,20)
print m

for i in range(m):
    print '%.6f %.6f' % (1000000, 1000000)
