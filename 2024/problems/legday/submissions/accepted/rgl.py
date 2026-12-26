#!/usr/bin/env python3

import emoji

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

day = 0
for i in range(5):
  answer += str(i+1) + ' '
  for j in range(7):
    if day < 31:
      if rest[day % n]:
        answer += emoji.emojize(':grinning_face_with_big_eyes:')
      elif leg[day % n]:
        answer += emoji.emojize(':leg:')
      elif arm[day % n] or True:
        answer += emoji.emojize(':flexed_biceps:')
      else:
        assert(False)
    day += 1
  answer += '\n'

print(answer, end='')
