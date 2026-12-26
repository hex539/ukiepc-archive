#!/usr/bin/env python3

a, b, c = map(float, input().split())
v = max(a/12, b/12, c/40)
print(' '.join(map(str, ((v-a/12)*12, (v-b/12)*12, (v-c/40)*40))))
