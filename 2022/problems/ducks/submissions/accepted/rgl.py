#!/usr/bin/env python3

from functools import total_ordering
from bisect import bisect_left
from heapq import merge

@total_ordering
class Pile(list):
  def __lt__(self, other): return self[-1] < other[-1]
  def __eq__(self, other): return self[-1] == other[-1]

def lis(n):
  piles = []
  for x in n:
    new_pile = Pile([x])
    i = bisect_left(piles, new_pile)
    if i != len(piles):
      piles[i].append(x)
    else:
      piles.append(new_pile)

  return len(piles)

n = int(input())
x = list(map(int, input().split()))
y = list(map(int, input().split()))
xy = list(zip(x, y))
xy = sorted(xy)
y = [-i[1] for i in xy]
print(lis(y))
