#!/usr/bin/env python

colours = dict(zip(['red','yellow','green','brown','blue','pink','black'], range(1,8)))
balls = sorted([colours[raw_input()] for i in range(int(raw_input()))])

print 1 if balls[-1] == 1 else sum([i + (balls[-1] if i == 1 and balls[-1] <> i else 0) for i in balls])
