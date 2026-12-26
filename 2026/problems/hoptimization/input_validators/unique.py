#!/usr/bin/env python3
import sys

k, n = map(int, input().split())
steps = input().split()

assert len(steps) == n
assert len(set(steps)) <= k

sys.exit(42)
