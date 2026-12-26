#!/usr/bin/env python
from math import e,log as l,pow as p
m,n = float(raw_input()),int(raw_input())
print '%.7f'%sum([m*p(e,sum([l(float(x)) for x in raw_input().split()]))for i in range(n)])
