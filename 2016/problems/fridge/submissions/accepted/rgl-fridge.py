#!/usr/bin/env python

from sys import stdout

have = [0 for i in range(10)]
for i in raw_input():
    have[ord(i) - ord('0')] += 1

res = [have[0] + 2, 0]
for i in range(1, 10):
    res = min(res, [have[i] + 1, i])

if res[1] == 0:
    stdout.write('1')
    res[0] -= 1
for i in range(res[0]):
    stdout.write(chr(ord('0') + res[1]))
stdout.write("\n")
