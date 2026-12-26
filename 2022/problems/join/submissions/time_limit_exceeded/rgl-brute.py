#!/usr/bin/env python3

goal = int(input())
n = int(input())
v = list(map(int,input().split()))

res = None
for i in range(n):
  for j in range(i):
    if v[i]+v[j] >= goal:
      if res is None: res = v[i]+v[j]
      res = min(res, v[i]+v[j]-goal)

if res is None:
  print('impossible')
else:
  print(res)
