#!/usr/bin/env bash

set -o pipefail

echo "compiling solution" >&2
sol=$(mktemp)
g++ -O0 -o "${sol}" ../submissions/accepted/rgl.cc

echo "generating tests" >&2
mkdir -p ../data/secret
../generators/shuffler.py 4 5 6 > ../data/secret/01.in

../generators/shuffler.py 20 21 1 > ../data/secret/02.in
../generators/shuffler.py 20 22 2 > ../data/secret/03.in
../generators/shuffler.py 20 23 3 > ../data/secret/04.in
../generators/shuffler.py 20 24 4 > ../data/secret/05.in

../generators/shuffler.py 200 200 15 > ../data/secret/06.in
../generators/shuffler.py 200 200 16 > ../data/secret/07.in
../generators/shuffler.py 200 200 17 > ../data/secret/08.in
../generators/shuffler.py 200 200 18 > ../data/secret/09.in
../generators/shuffler.py 200 200 19 > ../data/secret/10.in
../generators/shuffler.py 200 200 20 > ../data/secret/11.in
../generators/shuffler.py 200 200 21 > ../data/secret/12.in

echo "generating answers" >&2
for i in {01..12} ; do
  "${sol}" < ../data/secret/${i}.in > ../data/secret/${i}.ans &
done
