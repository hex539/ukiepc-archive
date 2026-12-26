#!/usr/bin/env python3

beginword = input()

values = dict()
for i, v in enumerate(map(int, input().split())):
    values[chr(i + ord('a'))] = v
def pointscore(x):
    res = 0
    for i in x:
        res += values[i]
    return res

dn = int(input())
d = dict()
for i in range(dn):
    x = input()
    d[x] = pointscore(x)

memo = dict()
memo[''] = 0
def solve(x):
    if x in memo:
        return memo[x]

    xs = pointscore(x)
    res = xs
    for t in range(len(x)+1):
        for s in range(t):
            if s != 0 or t != len(x):
                y = x[s:t]
                if y in d:
                    ys = d[y]
                    res = min(res, (xs - ys) + solve(y))
                    res = min(res, (xs - ys) + ys - solve(y))

    memo[x] = res
    return res

print(solve(beginword))
