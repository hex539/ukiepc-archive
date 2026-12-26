#!/usr/bin/env python
from math import *

xy = map(lambda i: map(float, raw_input().split()), range(int(raw_input())))
res = map(lambda i: 0.0, xy)

for dirn in [-1, 1]:
    tall = -1
    for i,v in (enumerate(xy) if dirn == 1 else reversed(list(enumerate(xy)))):
        if tall == -1 or xy[tall][1] <= v[1]:
            res[i] += 6.0
            tall = i
        else:
            res[i] += atan2(abs(xy[tall][0]-v[0]), xy[tall][1]-v[1]) * 12.0 / pi

for i in res:
    print('%.9f' % i)
