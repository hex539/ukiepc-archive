#!/usr/bin/env python

n = int(raw_input())
print sum(map(lambda i: 32/max(int(i)*2,1), raw_input().split())) / 16.0
