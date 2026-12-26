#!/usr/bin/env python3
import math
import itertools
from sys import stdin

n,g = map(float, stdin.readline().split())
v = [list(map(lambda x: x[0]*math.cos(math.radians(x[1])), [[float(i) for i in stdin.readline().split()]]))[0] for z in range(int(n))]
for i in list(itertools.accumulate(v[::-1]))[::-1]: print(math.sqrt(2*g*i))

