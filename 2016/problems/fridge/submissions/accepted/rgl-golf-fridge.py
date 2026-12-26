#!/usr/bin/env python

have = [0 for i in range(10)]
for i in raw_input(): have[ord(i) - ord('0')] += 1
res = [have[0] + 1.5, '0']
for i in range(1, 10): res = min(res, [have[i] + 1, chr(ord('0') + i)])
print ('1' if res[1] == '0' else '') + ''.join([res[1] for i in range(int(res[0]))])
