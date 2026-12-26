#!/usr/bin/env python
import sys

n = int(raw_input())
assert 1 <= n <= 21

colours = set(['red', 'yellow', 'green', 'brown', 'blue', 'pink', 'black'])
seen = set()

for i in range(n):
  s = raw_input()
  assert s in colours, '%s is not a colour' % (s)
  if s <> 'red':
    assert s not in seen, '%s occurred multiple times' % (s)
    seen.add(s)

sys.exit(42)
