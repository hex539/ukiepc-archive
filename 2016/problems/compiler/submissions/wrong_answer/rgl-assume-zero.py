#!/usr/bin/env python

n = int(raw_input())

y = 1 ; print 'ST Y'

while n > 0:
    if n % 2 == 1:
        print 'PH X'
        print 'PH Y'
        print 'AD'
        print 'PL X'
    n /= 2
    if n > 0:
        print 'PH Y'
        print 'PH Y'
        print 'AD'
        print 'PL Y'

print 'DI X'
