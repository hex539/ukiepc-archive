#!/usr/bin/env python
from collections import defaultdict

s = list(raw_input())
targets = defaultdict(set)
for i,c in enumerate(s): targets[c].add(i)

s = sorted(s)
current = defaultdict(set)
for i,c in enumerate(sorted(s)): current[c].add(i)

for c in sorted(current.keys()):
    fixed = current[c].intersection(targets[c])
    a = sorted(list(current[c].difference(fixed)))
    b = sorted(list(targets[c].difference(fixed)))
    for i,j in zip(a,b):
        current[s[j]].add(i) ; current[s[j]].remove(j)
        current[s[i]].add(j) ; current[s[i]].remove(i)
        s[i],s[j] = s[j],s[i]
        print j+1,i+1
