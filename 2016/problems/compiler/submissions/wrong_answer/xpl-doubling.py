#!/usr/bin/env python3

A = 'A'
X = 'X'
Y = 'Y'
def zero(reg): print('ZE', reg)
def one(reg): print('ST', reg)
def display(reg): print('DI', reg)
def push(reg): print('PH', reg)
def pop(reg): print('PL', reg)
def add(): print('AD')

if __name__ == '__main__':
  n = int(input())

  zero(A)
  for c in bin(n)[2:]:
    push(A)
    push(A)
    add()
    if c == '1':
      one(X)
      push(X)
      add()
    pop(A)
  display(A)

