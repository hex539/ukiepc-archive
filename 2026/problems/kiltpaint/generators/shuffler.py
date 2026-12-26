#!/usr/bin/env python3

import random
import sys

n = int(sys.argv[1])
m = int(sys.argv[2])
random.seed(int(sys.argv[3]))

cells = [['0' for j in range(m)] for i in range(n)]

if random.randint(0,1) == 0:
  pr = range(n)
  pc = random.sample(range(m), random.randint(0, m-1))
else:
  pr = random.sample(range(n), random.randint(0, n-1))
  pc = range(m)

def paint_row(i):
  def res():
    c = chr(ord('a') + random.randint(0, 25))
    for j in range(m): cells[i][j] = c
  return res

def paint_col(j):
  def res():
    c = chr(ord('a') + random.randint(0, 25))
    for i in range(n): cells[i][j] = c
  return res

operations = [paint_row(i) for i in pr] + [paint_col(j) for j in pc]
random.shuffle(operations)
for o in operations: o()

print('{} {}'.format(n, m))
for i in cells:
  print(''.join(i))
