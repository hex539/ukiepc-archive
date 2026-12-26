#!/usr/bin/env python

rhymes = dict()

# Single common word
word = raw_input().split()[-1]

# E lines, each <=100 letters in length, each space-separated lists of words
for i in range(int(raw_input())):
    ng = list(raw_input().split())
    for j in ng:
        if j not in rhymes:
            rhymes[j] = set()
        for k in ng:
            rhymes[j].add(k)

# P lines, each of two or three words, to check against keyword
for i in range(int(raw_input())):
    suffix = raw_input().split()[-1]
    ok = False
    for a in filter(lambda x: x in rhymes, map(lambda x: suffix[x:], range(len(suffix)))):
        for b in map(lambda x: word[x:], range(len(word))):
            if b in rhymes[a]:
                ok = True
    print ('YES' if ok else 'NO')
