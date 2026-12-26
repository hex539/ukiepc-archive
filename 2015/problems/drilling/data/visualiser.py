#!/usr/bin/env python

import numpy as np
import matplotlib.pyplot as mp

mp.plot(0,0,"o")

for i in range(int(raw_input())):
    arr = map(int, raw_input().split())
    assert(len(arr) == arr[2]*2 + 3)
    h0,h1 = arr[:2]
    xy = zip(arr[3::2],arr[4::2])
    for j in range(len(xy)):
        k = (j+1) % len(xy)
        l = zip(xy[j],xy[k])
        mp.plot(l[0],l[1],color='k',linestyle='-',linewidth=2)

mp.axis('equal')
mp.show()
