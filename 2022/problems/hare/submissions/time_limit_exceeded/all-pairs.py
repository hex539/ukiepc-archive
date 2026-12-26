#!/usr/bin/env python3

from fractions import Fraction
from operator import mul

n = int(input())
xs = list(map(float,input().split()))
ys = list(map(float,input().split()))
v = list(sorted(zip(xs, ys)))

def interpolate(a,x):
    return a[0] + a[1] * x

def intersect(a,b):
    # y = a[0] + a[1] * t
    # y = b[0] + b[1] * t
    # (a[0] - b[0]) = (b[1] - a[1]) * t
    return (a[0] - b[0]) / (b[1] - a[1])

def get_answer(x):
    answer_lo = 1e120
    answer_hi = -1e120
    for i in range(n):
        answer_lo = min(answer_lo, interpolate(v[i],x))
    for i in range(n):
        answer_hi = max(answer_hi, interpolate(v[i],x))
    return answer_hi - answer_lo

res = get_answer(0)
for i in range(n):
    for j in range(i):
        if v[i][1] != v[j][1]:
            xx = intersect(v[i], v[j])
            if xx > 0:
                res = min(res, get_answer(xx))

print('{:.6f}'.format(res))
