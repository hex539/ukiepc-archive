#!/usr/bin/env python3

goal = int(input())
n = int(input())
v = sorted(list(map(int,input().split())))

res = None

j = n-1
for i in range(n):
  while j > i and v[i]+v[j] >= goal:
    if res is None: res = v[i]+v[j]
    res = min(res, v[i]+v[j]-goal)
    j -= 1
  if j + 1 < n:
    j += 1

if res is None:
  print('impossible')
else:
  print(res)
