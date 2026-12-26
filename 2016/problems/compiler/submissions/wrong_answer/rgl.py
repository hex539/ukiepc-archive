#!/usr/bin/env python

n = int(raw_input())

#
# Worst case: 255 (prints 63 instructions)
#

x = 0 ; print 'ZE X'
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
