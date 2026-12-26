#!/usr/bin/env python

print 1

h0 = 4
h1 = 5
m = 10**4
print h1,h0,m

for i in range(m/2):
    print i*10 - m*10/4 + 5, (i%2)*10,

for i in range(m/2-1,-1,-1):
    print i*10 - m*10/4 + 5, ((i%2) - 1) * 10,
