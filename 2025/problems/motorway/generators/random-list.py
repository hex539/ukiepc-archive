#!/usr/bin/env python3
from random import randint

n = randint(3, 1000000)
v = sorted(list(set([randint(0, 1000000000) for i in range(n)])))
n = len(v)

print(n)
print(' '.join(map(str, v)))
