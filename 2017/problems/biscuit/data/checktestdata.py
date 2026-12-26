#!/usr/bin/env python3
import sys

MAX_C = 10
MIN_N = 3
MAX_N = 100
MIN_X = -10000
MAX_X = 10000
MIN_Y = MIN_X
MAX_Y = MAX_X


def main():
  c = float(input())
  assert 0 < c <= MAX_C, c
  n = int(input())
  assert MIN_N <= n <= MAX_N, n
  for _ in range(n):
    x, y = map(float, input().split())
    assert MIN_X <= x <= MAX_X, x
    assert MIN_Y <= y <= MAX_Y, y


if __name__ == '__main__':
  main()
