#!/usr/bin/env python

def line(i):
    l = map(float,raw_input().split())
    return l[0] * l[1]

m = float(raw_input())
n = int(raw_input())
print '%.7f' % (sum(map(line, range(n))) *  m)
