#!/usr/bin/env python3

letters = '''
.a. bbb .cc dd. eee fff ggg h.h iii jjj k.k l.. m.m n.n ooo ppp qqq rrr sss ttt u.u v.v w.w x.x y.y zzz.
aaa b.b cc. ddd e.. f.. g.. h.h .i. .j. kkk l.. mmm nnn o.o p.p q.q r.r ss. ttt u.u v.v w.w xxx yyy ..z.
a.a bb. c...d.d eee fff g.g hhh .i. .j. kk. l.. mmm nnn o.o ppp qqq rr. .s. .t. u.u vvv www .x. .yy .zz.
aaa b.b cc. ddd e.. f.. g.g h.h .i. .j. kkk l.. m.m nnn o.o p.. ..q rrr .ss .t. uuu .v. www xxx .y. zz..
a.a bbb .cc dd. eee f.. ggg h.h iii jj. k.k lll m.m n.n ooo p.. ..q r.r sss .t. .u. .v. .w. x.x yy. zzz.
'''.upper().replace(' ', '.').split('\n')[1:-1]

a = input()
b = input()

res = ''
fixed = False
for i in range(len(letters)):
  for j in a:
    jx = ord(j.lower()) - ord('a')
    res += letters[i][jx*4:jx*4+4]
  if res[-2] != '.' and not fixed:
    l = 1
    while len(res)-2-l>=0 and l<=len(b) and res[-2-l] != '.':
      l += 1
    res = res[:-1-l] + b + '.' * (l - 1) + '\n'
    fixed = True
    continue
  res += '.' * (len(b) - 2) + '\n'

print(res[:-1])
