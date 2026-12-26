#!/usr/bin/env python3

n = int(input())
v = map(int, input().split())
print(sum(sorted(v)[n//3::2]))
