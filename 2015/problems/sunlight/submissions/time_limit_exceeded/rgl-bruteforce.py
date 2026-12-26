#!/usr/bin/env python
from math import *

xy = map(lambda i: map(float, raw_input().split()), range(int(raw_input())))
for i in xy:
  a = min([pi/2.0] + map(lambda p: atan2(abs(p[0]-i[0]), p[1]-i[1]), filter(lambda q: q[0] < i[0], xy)))
  b = min([pi/2.0] + map(lambda p: atan2(abs(p[0]-i[0]), p[1]-i[1]), filter(lambda q: q[0] > i[0], xy)))
  print('%.9f' % ((a+b)*12/pi))
