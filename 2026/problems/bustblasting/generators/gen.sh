#!/bin/bash

set -o pipefail
set -e

GEN=../generators/three-mazes.py

mkdir -p ../data/secret

pypy3 $GEN 90 1 > ../data/secret/02.in
pypy3 $GEN 80 2 > ../data/secret/03.in
pypy3 $GEN 80 3 > ../data/secret/04.in
pypy3 $GEN 80 4 > ../data/secret/05.in
pypy3 $GEN 80 5 --scale 300 > ../data/secret/06.in

# a max test of a sort
g++ n_peaks.cpp -o n_peaks
./n_peaks > ../data/secret/07.in

# a test with no pieces in the intersection, not prohibited by the statement
cat > ../data/secret/08.in <<EOF
4 -10000 0 10000 0 10000 10000 -10000 10000
4 -10000 -10000 10000 -10000 10000 0 -10000 0
4 -10000 -10000 10000 -10000 10000 10000 -10000 10000
EOF

