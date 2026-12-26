#!/usr/bin/env python
from sys import stderr,exit

n,m = map(int,raw_input().split())
inf = 2**70

def arrive(edges, where, when):
  at = [inf for i in range(n)]
  at[where] = when
  for i in edges:
    if at[i[1]-1] <= i[0]:
      assert i[1] < n
      assert i[1] > 0
      assert len(i) == 3
      at[i[1]] = min(at[i[1]], i[2])
  return at[-1]

t = map(lambda i: map(int, raw_input().split()), range(m))
jp = sorted(map(lambda x: [x[1],     x[0],x[2]     ], t))
uk = sorted(map(lambda x: [x[1]+x[3],x[0],x[2]+x[3]], t))

#print jp
#print ''
#print uk

for i in sorted(filter(lambda x: x[1] == 1, jp)):
  res = arrive(uk,0,i[0]) - arrive(jp[1:],1,i[2])
  if res >= 1800:
    stderr.write('%d %d %d\n' % (i[0],arrive(uk,0,i[1]),arrive(jp,1,i[2])))
    print i[0]
    exit(0)

print 'impossible'
