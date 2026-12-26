#!/usr/bin/env python3

from random import randint

max_dist = 15000
print(max_dist)

people = [[0,1]]
for i in range(1,40):
  ms = randint(1, max_dist - 5000)
  mss = max(ms, people[i-1][1])
  people += [[people[-1][0] + randint(mss, max_dist), ms]]

x = set([i[0] for i in people])
while len(x) < 1000:
  x.add(randint(0, people[-1][0]))
x = sorted(x)

xd = dict()
for i in range(len(x)):
  xd[x[i]] = i

print(len(x))
print(' '.join([str(i) for i in x]))

px = sorted(set([randint(1,len(x)) for i in range(1000)]))
print(len(people))
for i in people:
  print(i[1], xd[i[0]]+1)
