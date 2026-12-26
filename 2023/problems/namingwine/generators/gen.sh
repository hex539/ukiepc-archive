#!/bin/bash

SCRIPT='../generators/nonsense.pl'

perl ${SCRIPT} 1 10 3 > secret/01.in
perl ${SCRIPT} 2 10 10 > secret/02.in
perl ${SCRIPT} 3 100 10 > secret/03.in
perl ${SCRIPT} 4 1000 100 > secret/04.in
perl ${SCRIPT} 5 10000 100 > secret/05.in
perl ${SCRIPT} 6 10000 10000 > secret/06.in

for i in {01..06}
  do
    ../submissions/accepted/rgl.py < secret/$i.in > secret/$i.ans
  done
