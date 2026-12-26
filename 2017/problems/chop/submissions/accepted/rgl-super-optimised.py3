#!/usr/bin/env python3
from sys import stdin as s

n,v,h = map(lambda i: list(map(int, s.readline().split())), range(3))
print (sorted(v,key=lambda x: h[0] % x)[0])
