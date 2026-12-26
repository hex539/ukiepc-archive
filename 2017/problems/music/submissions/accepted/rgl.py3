#!/usr/bin/env python3

input()
print(sum(map(lambda i: 32/max(int(i)*2,1), input().split())) / 16.0)
