#!/bin/bash

set -o pipefail
set -e -x

gen=$(mktemp)
g++ -O0 -std=c++20 -o ${gen} ../generators/partitioner.cc

mkdir -p ../data/secret

${gen} --n=21 --seed=101 > ../data/secret/01.in &
${gen} --n=21 --seed=113 > ../data/secret/02.in &
${gen} --n=21 --seed=124 > ../data/secret/03.in &
${gen} --n=21 --seed=136 > ../data/secret/04.in

${gen} --n=120 --seed=101 > ../data/secret/05.in &
${gen} --n=123 --seed=111 > ../data/secret/06.in &
${gen} --n=126 --seed=121 > ../data/secret/07.in &
${gen} --n=129 --seed=133 > ../data/secret/08.in

${gen} --n=100002 --seed=213 > ../data/secret/09.in &
${gen} --n=400002 --seed=456 > ../data/secret/10.in
