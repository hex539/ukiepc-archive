#!/usr/bin/env python
from random import randint

# Generate an initial set
n = 12
weights = list(map(lambda x: randint(-2000, +2000), range(n)))

xy = []
for i in range(n):
    xy += [[0,0]]
    ok = False
    while not ok:
        xy[i][0] = randint(51,59)
        xy[i][1] = randint(11,89)

        ok = True
        for j in range(i):
            if max(abs(xy[j][0]-xy[i][0]),abs(xy[j][1]-xy[i][1])) <= 1:
                ok = False

# xy = sorted(xy)
for i in range(len(xy)):
    if i % 2 == 1:
        weights[i] = 9900 / 5
    else:
        weights[i] = 9900 / 6

weights[-1] = weights[-3] / 15
weights[-3] -= weights[-1]

print n
for i in range(n):
    print xy[i][0],xy[i][1],weights[i]
