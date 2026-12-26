#!/bin/bash

set -e

for i in 1 2 3 4
  do
    echo -e "\033[01;32mDrawing sample ${i}...\033[0m" >&2
    asy -o - -f pdf problem_statement/visualize.asy < data/sample/$i.ans > problem_statement/sample$i.pdf
  done
