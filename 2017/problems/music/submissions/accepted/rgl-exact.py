#!/usr/bin/env python

n = int(raw_input())
res = sum(map(lambda i: 32/max(int(i)*2,1), raw_input().split()))
print '%d.%04d' % (res/16, (res%16)*625)
