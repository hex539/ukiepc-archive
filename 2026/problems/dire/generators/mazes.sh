#!/bin/bash

set -o pipefail
set -e
set -x

GEN=../generators/maze.py

pypy3 $GEN 2000 11 --no-perturb > ../data/secret/r_38.in
pypy3 $GEN 5000 22 --perturb > ../data/secret/r_39.in
pypy3 $GEN 10000 33 --perturb > ../data/secret/r_40.in
pypy3 $GEN 95000 44 --perturb > ../data/secret/r_41.in
