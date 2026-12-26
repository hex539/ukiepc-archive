#!/usr/bin/env python3
from math import sin, cos, pi

a = 5000

geom_a = [
    (1, 0),
    (0, -1),
    (-1, 0),
    (-a-2, 2*a-1),
    (-2, 2*a),
    (0, 2*a),
    (-a, 2*a-1),
]

geom_b = [
    (2, 0),
    (0, -2),
    (-a-2, a-1),
    (a-2, a+1),
    (a-1, a+1),
    (-1, a),
]

with open("data/secret/21.in", "w") as f:
  print(len(geom_a), file=f)
  for x, y in geom_a:
    print('{:d} {:d}'.format(x, y), file=f)
  print(len(geom_b), file=f)
  for x, y in geom_b:
    print('{:d} {:d}'.format(x, y), file=f)
