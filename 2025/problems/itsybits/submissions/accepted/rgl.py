#!/usr/bin/env python3

n = int(input())
r = 1
while 2 ** r <= n:
  r *= 2

if r == 1:
  print('1 bit')
else:
  print('{} bits'.format(r))
