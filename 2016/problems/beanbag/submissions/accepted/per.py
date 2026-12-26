#!/usr/bin/env python2
from sys import stdin

B = int(stdin.readline())
V = map(int, stdin.readline().split())
T = int(stdin.readline())
S = [sum(map(lambda x: 2**(int(x)-1), stdin.readline().split()[1:])) for _ in range(T)]

print max(sum(V[i] for i in range(B) if ~M & 1<<i)
          for M in range(2**B) if next((0 for s in S if M & s == 0), 1))
