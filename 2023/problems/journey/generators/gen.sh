#!/bin/bash
set -x

python3 ./generators/linear.py 3 > data/secret/01.in
python3 ./generators/linear.py 10 > data/secret/02.in

python3 ./generators/web.py 3 > data/secret/03.in
python3 ./generators/web.py 5 > data/secret/04.in
python3 ./generators/web.py 50 > data/secret/05.in
python3 ./generators/web.py 100 > data/secret/06.in
python3 ./generators/web.py 1000 > data/secret/07.in

python3 ./generators/linear.py 100 > data/secret/08.in
python3 ./generators/linear.py 1000 > data/secret/08.in
python3 ./generators/linear.py 10000 > data/secret/09.in
# python3 ./generators/linear.py 100000 > data/secret/10.in

g++ -o solution.out submissions/accepted/rgl.cc

for i in {01..09}
  do
    ./solution.out < data/secret/$i.in > data/secret/$i.ans
  done

rm -f solution.out
