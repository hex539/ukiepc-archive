#!/usr/bin/env python3

import sys

from bisect import *

input = lambda: sys.stdin.readline().rstrip("\r\n")
sint = lambda: int(input())
mint = lambda: map(int, input().split())
aint = lambda: list(map(int, input().split()))
###############################################
from collections import Counter
from itertools import product

def get_prime_factors(num):
    prime_factors = [1] * num
    for i in range(2, num):
        if prime_factors[i] > 1:  # i is not prime
            continue
        prime_factors[i]=i
        for j in range(i*i, num, i): # i is prime prime.append(i)
            prime_factors[j] = i
    return prime_factors

def get(n):
    pf=[]
    while n>1:
        pf.append(pp[n])
        n//=pp[n]
    pfc=Counter(pf)
    powers=[[f**i for i in range(2*c+1)] for f,c in pfc.items()]
    ret=[]
    for i in product(*powers):
        f=1
        for j in i:f*=j
        ret.append(f)
    ret.sort()
    ix=bisect(ret,n)
    return [n+ret[ix-2],n+ret[ix]]

n = sint()
pp=get_prime_factors(n + 1)
print(*get(n))
