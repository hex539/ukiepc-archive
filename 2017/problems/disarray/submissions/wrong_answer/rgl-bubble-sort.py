#!/usr/bin/env python

# Read the string
s = raw_input()

# Sort the string
for i in range(len(s)):
    for j in range(i):
        print j+1,i+1

# Generate a permutation
t = sorted(zip(s, range(len(s))))

# Apply the permutation using swaps
for i in range(len(s)):
    if t[i] is None:
        continue
    p = [i]
    while t[p[-1]][1] <> p[0]:
        p += [t[p[-1]][1]]
    for j in range(len(p)-2,-1,-1):
        a,b = (p[j],p[j+1]) if t[p[j]] < t[p[j+1]] else (p[j+1],p[j])
        t[a],t[b] = t[b],t[a]
        print b+1,a+1
    for j in p:
        t[j] = None
