#!/usr/bin/env python

import math
import numpy as np
import matplotlib.pyplot as mp

r = 0.95

for i in range(int(raw_input())):
    x,y,w = map(int, raw_input().split())
    x = [x-r, x+r, x+r, x-r]; x += x[:1]
    y = [y-r, y-r, y+r, y+r]; y += y[:1]
    mp.plot(x,y,color='k',linestyle='-',linewidth=2)

try:
    xy = map(int,raw_input().split())
    mp.plot(xy[0::2],xy[1::2],linestyle='-',linewidth=4)

    l = 0.0
    for i in range(2, len(xy), 2):
        l += math.hypot(xy[i+0]-xy[i-2],xy[i+1]-xy[i-1])
    print 'len =', l
except:
    pass

mp.axis('equal')
mp.show()
