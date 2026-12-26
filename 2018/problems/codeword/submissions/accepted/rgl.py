#!/usr/bin/env python

r,c = map(int, raw_input().split())
n = int(raw_input())
mod = 10**9 + 7

def iterate(val):
  global r, c
  total = sum(map(sum, val)) % mod

  res = [[total for j in range(c)] for i in range(r)]
  for i in range(r):
    for j in range(c):
      for k in range(max(i-1,0), min(i+2,r)):
        for l in range(max(j-1,0), min(j+2,c)):
          res[k][l] = (res[k][l] + mod - val[i][j]) % mod

  return res

valid = [[1 for j in range(c)] for i in range(r)]
for i in range(n-1):
  valid = iterate(valid)

print sum(map(sum, valid)) % mod
