#!/usr/bin/env python
import random

n = int(random.randint(1,4))
g = random.random() * 99.0 + 1.0
print n,g

for i in range(n):
    l = random.randint(1,10**4)
    a = random.randint(1, 89)
    print l,a
