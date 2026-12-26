#!/usr/bin/env python3
from math import log2, ceil

n = int(input())
r = ceil(log2(n + 1))

r = 2**ceil(log2(int(log2(n)) + 1))

if r == 1:
  print('1 bit')
else:
  print('{} bits'.format(r))
