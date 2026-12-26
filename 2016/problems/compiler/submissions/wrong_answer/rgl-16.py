#!/usr/bin/env python
import sys

n = int(raw_input())

#
# Worst case: 255 (prints 60 instructions)
#
# Generate 1,4,16 and greedily factorise our answer as N=16x+4y+z
#

# Generate 0
if n == 0:
    print 'ZE X'
    print 'DI X'
    sys.exit(0)

# X=1
print 'ST X'

# Y=16
print 'PH X'
print 'PH X'
print 'PH X'
print 'PH X'
print 'AD'
print 'AD'
print 'AD'
print 'PL Y' # 4
print 'PH Y'
print 'PH Y'
print 'PH Y'
print 'PH Y'
print 'AD'
print 'AD'
print 'AD'
print 'PL A' # 16

stk = 0
for i in range(n/16):
    print 'PH A'
    stk+=1
for i in range((n/4)%4):
    print 'PH Y'
    stk+=1
for i in range(n%4):
    print 'PH X'
    stk+=1

for i in range(stk-1):
    print 'AD'
print 'PL X'
print 'DI X'
