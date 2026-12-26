#!/usr/bin/env python

s = raw_input()
x = 0
l = len(s)
for o in range(int(raw_input())):
  a,l = map(int, raw_input().split())
  x += a

print ''.join(s[x:x+l])
