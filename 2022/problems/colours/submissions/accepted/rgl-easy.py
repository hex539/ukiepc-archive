#!/usr/bin/env python3

n = int(input())
w = input().split()

def gcd(a, b):
    if b == 0:
        return a
    else:
        return gcd(b, a % b)

have = set()
r, g, b = (0, 0, 0)
for i in w:
    if i == 'red':
        r += 1
    elif i == 'green':
        g += 1
    elif i == 'blue':
        b += 1
    common = gcd(gcd(r, g), b)
    have.add((r//common, g//common, b//common))

print(len(set(have)))
