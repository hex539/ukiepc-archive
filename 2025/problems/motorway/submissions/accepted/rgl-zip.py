#!/usr/bin/env python3

n = int(input())
v = list(map(int, input().split()))

worst = max(map(lambda x: x[0]-x[1], zip(v[1:], v[:-1])))
best = min(map(lambda x: x[0]-x[1], zip(v[2:], v[:-2])))

print(max(worst,best))
