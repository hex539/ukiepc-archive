#!/usr/bin/env python3

n = int(input())
v = list(map(int, sorted(input().split())))
print(sum(v[n//3::2]))
