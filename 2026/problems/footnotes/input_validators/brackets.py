#!/usr/bin/env python3
from sys import exit

s = input()
assert(1 <= len(s) and len(s) <= 10**6)

level = 0
chars = 0

for i in s:
  if i == '(':
    level += 1
  elif i == ')':
    level -= 1
    if level < 0:
      print('Closed too many brackets')
      exit(1)
  else:
    if not (ord('a') <= ord(i) and ord(i) <= ord('z')):
      print('Illegal character ' + i)
      exit(1)
    chars += 1

if '()' in s:
  print('String contains ()')
  exit(1)

if chars < 3:
  print('Not enough letters')
  exit(1)

if level != 0:
  print('Opened too many brackets')
  exit(1)

exit(42)
