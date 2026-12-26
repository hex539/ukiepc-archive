#!/usr/bin/env python3
from sys import exit

s = input()
assert(len(s) % 3 == 2)
n = len(s) // 3

assert(n <= 10**3)

assert(s[n] == '+')
assert(s[2*n+1] == '=')

for x in (s[:n], s[1+n:1+2*n], s[2+2*n:]):
  for i in x:
    assert(ord('a') <= ord(i) <= ord('e'))

exit(42)
