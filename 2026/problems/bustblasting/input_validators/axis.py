#!/usr/bin/env python3
import sys

for tp in range(3):
  row = list(map(int, input().split()))
  n = row[0]
  xy = list(zip(row[1::2], row[2::2]))

  assert (len(xy) == n)

  area = 0

  j = n-1
  for i in range(n):
    assert (xy[i][0] == xy[j][0] or xy[i][1] == xy[j][1])
    assert (xy[i][0] != xy[j][0] or xy[i][1] != xy[j][1])
    area += (xy[i][1] * xy[j][0]) - (xy[i][0] * xy[j][1])
    j = i

  assert (area > 0)

sys.exit(42)
