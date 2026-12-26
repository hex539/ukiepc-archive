#!/usr/bin/env python

n = int(raw_input())
notes = map(int, raw_input().split())
notes = filter(lambda i: i>0, notes)
print sum([1.0/i for i in notes])
