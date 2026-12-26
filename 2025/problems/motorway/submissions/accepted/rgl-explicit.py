#!/usr/bin/env python3

n = int(input())
v = list(map(int, input().split()))

answer = [0 for i in range(n)]

cost = 0
for i in range(1, n):
  answer[i] = max(answer[i], cost)
  cost = max(cost, v[i] - v[i-1])

cost = 0
for i in range(n-2, -1, -1):
  answer[i] = max(answer[i], cost)
  cost = max(cost, v[i+1] - v[i])

for i in range(1, n-1):
  answer[i] = max(answer[i], v[i+1] - v[i-1])

print(min(answer[1:-1]))
