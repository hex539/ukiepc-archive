#!/usr/bin/env python3
import random

random.seed()

pts = set()
for i in range(25):
  (x, y) = (random.randint(1, 299), random.randint(1, 698))
  pts.add((x, y))

h = random.randint(101, 200)
print('{} {}'.format(len(pts), h))
for i in pts:
  colour = 'red' if random.randint(1, 2) != 10 else 'grn'
  value = random.randint(1, 1000)
  print(i[0], i[1], colour, value)
