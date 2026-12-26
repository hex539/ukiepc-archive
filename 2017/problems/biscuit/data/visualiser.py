#!/usr/bin/env python

import numpy as np
import matplotlib.pyplot as mp

ss = 0 # float(raw_input())
n = int(raw_input())

# Origin

xy = map(lambda x: map(float, raw_input().split()), range(n))
print xy
for j in range(len(xy)):
    k = (j+1) % len(xy)
    l = zip(xy[j],xy[k])
    mp.plot(l[0],l[1],color='k',linestyle='-',linewidth=2)

try:
    centre = float(raw_input())
    y_min = min(map(lambda v: v[1], xy))
    y_max = max(map(lambda v: v[1], xy))
    for d in [-ss/2, +ss/2]:
        mp.plot([centre+d,centre+d],[y_min,y_max],color='k',linestyle='-',linewidth=1)
except EOFError:
    pass

mp.axis('equal')
mp.show()
