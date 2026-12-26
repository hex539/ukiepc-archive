#!/usr/bin/env python3

import random

n = int(input())
rest = []
arm = []
leg = []

for i in range(n):
  s = input()
  rest += ['rest' in s]
  arm += ['arm' in s]
  leg += ['leg' in s]

answer = u''

emoji_rest = random.choice('🤐🤑🤓🤒🤔🤕🤖🤗🤠🤡🤢🤣🤤🤥🤦🤧🤨🤩🤪🤫🤬🤭🤮🤯🥰🥱🥲🥳🥴🥵🥶🥸🥹🥺🥺🦁🦄🦊🦒🦓🧐')
emoji_leg = random.choice(['🦵', '🦵🏻', '🦵🏼', '🦵🏽', '🦵🏾', '🦵🏿', '🦿'])
emoji_arm = random.choice(['💪', '💪🏻', '💪🏼', '💪🏽', '💪🏾', '💪🏿', '🦾'])

day = 0
for i in range(5):
  answer += str(i+1) + ' '
  for j in range(7):
    if day < 31:
      if rest[day % n]:
        answer += emoji_rest
      elif leg[day % n]:
        answer += emoji_leg
      elif arm[day % n] or True:
        answer += emoji_arm
      else:
        assert(False)
    day += 1
  answer += '\n'

print(answer, end='')
