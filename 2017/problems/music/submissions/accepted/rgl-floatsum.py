#!/usr/bin/env python

n = int(raw_input())
print sum(map(lambda i: 1.0/max(int(i),0.5), raw_input().split()))
