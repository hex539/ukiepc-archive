#!/usr/bin/env python
from sys import exit

max_sep = int(raw_input())

raw_input()
v = map(int, raw_input().split())
people = map(lambda p: [p[0], p[1]-1], map(lambda i: map(int, raw_input().split()), range(int(raw_input()))))

def solve(l,r):
    if l+1==r:
        res = [l] * (len(v) - 1 - people[l][1])
        return res
    else:
        pos = dict()
        for i in range(l,r):
            pos[i] = people[i][1]

        mid = int((l + r) / 2)
        a = solve(l,mid)
        b = solve(mid,r)
        i = 0
        j = 0
        res = []
        while i < len(a) or j < len(b):
            if i < len(a) and a[i] <> mid-1 or j == len(b):
                res += [a[i]]
                i += 1
            elif j < len(b) and b[j] <> mid or i == len(a):
                res += [b[j]]
                j += 1
            else:
                if v[pos[mid]+1] - v[pos[mid-1]] <= max_sep:
                    res += [mid]
                    j += 1
                elif v[pos[mid]] - v[pos[mid-1]+1] >= max(people[mid-1][0], people[mid][0]):
                    res += [mid-1]
                    i += 1
                else:
                    print 'impossible'
                    exit(0)
            pos[res[-1]] += 1
        return res

print ' '.join(map(lambda i: str(i+1), solve(0,len(people))))
