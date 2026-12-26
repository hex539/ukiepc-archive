#!/usr/bin/env python

me,n,m = map(int, raw_input().split()) ; me = 2**(me-1)
print bin(me | reduce(lambda a,b: a|b, filter(lambda x: (x & me) <> 0, map(lambda i: int(raw_input()[::-1],2), range(n))), 0)).count('1') - 1
