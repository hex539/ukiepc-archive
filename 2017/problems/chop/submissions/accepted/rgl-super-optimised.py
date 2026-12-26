#!/usr/bin/env python2

n,v,h = map(lambda i: list(map(int, raw_input().split())), range(3))
print sorted(v,key=lambda x: h[0] % x)[0]
