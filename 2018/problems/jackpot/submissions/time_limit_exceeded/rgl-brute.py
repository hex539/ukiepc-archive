#!/usr/bin/env python

data = raw_input().split()
n = int(data[0])
cash = int(data[1])
factor = float(data[2])

def payout(d):
  return max(0, cash - pow(factor * d, 2))

def chance(d):
  if 0 <= d < n:
    return 1.0 / (n - d)
  else:
    return 0.0

best = (-1, -1)
for d in range(0, n):
  best = max(best, (payout(d) * chance(d), d))

print best[0]
