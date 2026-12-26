#!/usr/bin/env python3
from math import factorial

n,k = map(int, input().split())

res = 0
for i in range(1,k+1):
    val = n - int((i-n) % 2) if i >= n else i
    res += val * factorial(k) // factorial(i) // factorial(k-i)

precision = 10
print('%.10f' % (res / float(2**k)))
