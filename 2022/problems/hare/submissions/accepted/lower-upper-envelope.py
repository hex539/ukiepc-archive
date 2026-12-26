#!/usr/bin/env python3

from fractions import Fraction
from operator import mul

n = int(input())
xs = list(map(float,input().split()))
ys = list(map(float,input().split()))
v = list(sorted(zip(xs, ys)))
v = v[::-1]

def interpolate(a,x):
    return a[0] + x * a[1]

def intersect(a,b):
    # y = a[0] + a[1] * t
    # y = b[0] + b[1] * t
    # (a[0] - b[0]) = (b[1] - a[1]) * t
    return (a[0] - b[0]) / (b[1] - a[1])

# Upper envelope
slow = [v[0]]
for i in range(1,n):
    if v[i][1] > slow[-1][1]:
        while len(slow) >= 2 and intersect(v[i],slow[-2]) <= intersect(slow[-1], slow[-2]):
            slow.pop()
        slow += [v[i]]

# Lower envelope
fast = [v[-1]]
for i in range(n-2,-1,-1):
    if v[i][1] < fast[-1][1]:
        while len(fast) >= 2 and intersect(v[i],fast[-2]) <= intersect(fast[-1], fast[-2]):
            fast.pop()
        fast += [v[i]]

# Default answer - take the photo at the start
answer_fast = 1e60
answer_slow = -1e60
for i in fast:
    answer_fast = min(answer_fast, interpolate(i,0))
for i in slow:
    answer_slow = max(answer_slow, interpolate(i,0))
answer = answer_slow - answer_fast

# print 'fast=',fast
# print 'slow=',slow
# print '%.4f - %.4f' % (interpolate(slow[0],0), interpolate(fast[0],0))

i = 0
j = 0
while i+1 < len(slow) or j+1 < len(fast):
    if j+1 == len(fast) or i+1 < len(slow) and intersect(slow[i],slow[i+1]) < intersect(fast[j],fast[j+1]):
        x = intersect(slow[i],slow[i+1])
        i += 1
    else:
        x = intersect(fast[j],fast[j+1])
        j += 1
    x = max(0.0, x)
    # print 'evaluating',x,'for',interpolate(slow[i],x),interpolate(fast[j],x),'with',slow[i],fast[j]
    answer = min(answer, interpolate(slow[i],x) - interpolate(fast[j],x))

print('%.4f' % answer)
