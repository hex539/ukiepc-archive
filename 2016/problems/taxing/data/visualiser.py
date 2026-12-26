#!/usr/bin/env python

import numpy as np
import matplotlib.pyplot as mp

# number of bands.
b = int(raw_input())
sp = map(lambda x: map(float, raw_input().split()), range(b))
print sp

o = float(raw_input())

# friends
f = int(raw_input())
eg = map(lambda x: map(float, raw_input().split()), range(f)) 
print eg



x = 0;
y = 0;
for j in range(len(sp)):
    mp.plot([x,x + (sp[j][0] * (1-(sp[j][1]/100)))],[y,y + sp[j][0]],color='k',marker='o',linestyle='-',linewidth=2)
    y = y + sp[j][0]
    x = x + (sp[j][0] * (1-(sp[j][1]/100)))

mp.xlabel('Net')
mp.ylabel('Gross')
mp.xlim(0,x)
mp.ylim(0,y)
mp.grid(color='r', linestyle='dashed', linewidth=1)
# mp.axis('equal')
mp.show()
