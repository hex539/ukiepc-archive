#!/bin/sh

N=$(grep -v '^\\' statement/problem.en.tex  | grep -oi 'r' | wc -l)
echo $((N + 4))
