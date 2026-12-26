#!/usr/bin/env bash

set -o pipefail

echo "compiling generator" >&2
gen=$(mktemp)
g++ -O0 -o "${gen}" ../generators/gen.cc

echo "compiling solution" >&2
sol=$(mktemp)
g++ -O0 -o "${sol}" ../submissions/accepted/generated-bitmask.cc

echo "generating tests" >&2
mkdir -p ../data/secret

${gen} 6 50000 0 23451 > ../data/secret/01.in
${gen} 6 50000 1 12345 > ../data/secret/02.in
${gen} 6 50000 2 51234 > ../data/secret/03.in
${gen} 6 50000 3 45123 > ../data/secret/04.in

${gen} 16 50000 0 23451 > ../data/secret/05.in
${gen} 16 50000 1 12345 > ../data/secret/06.in
${gen} 16 50000 2 51234 > ../data/secret/07.in
${gen} 16 50000 3 45123 > ../data/secret/08.in

echo "generating answers" >&2
for i in {01..08} ; do
  "${sol}" < ../data/secret/${i}.in > ../data/secret/${i}.ans &
done
