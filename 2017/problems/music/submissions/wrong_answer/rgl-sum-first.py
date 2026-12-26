#!/usr/bin/env python

n = int(raw_input())
notes = map(int, raw_input().split())
notes = sum(notes)
print 15.0 / notes
