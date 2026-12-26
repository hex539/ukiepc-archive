#!/usr/bin/env python3
import sys

n, a, b = map(int, input().split())
xy = [tuple(map(int, input().split())) for i in range(n)]

area = 0

j = n-1
for i in range(n):
  area += (xy[i][1] * xy[j][0]) - (xy[i][0] * xy[j][1])
  j = i

assert (area > 0)

sys.exit(42)
