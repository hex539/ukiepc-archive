#!/usr/bin/env python

n = int(raw_input())

instructions = []

x = 0 ; instructions += ['ZE X']
y = 1 ; instructions += ['ST Y']

while n > 0:
    if n % 2 == 1:
        instructions += ['PH X']
        instructions += ['PH Y']
        instructions += ['AD']
        instructions += ['PL X']
    n /= 2
    if n > 0:
        instructions += ['PH Y']
        instructions += ['PH Y']
        instructions += ['AD']
        instructions += ['PL Y']

instructions += ['DI X']

remaining = 40 - len(instructions)
instructions = ['ZE A' for i in range(remaining+1)] + instructions

for i in instructions:
    print i
