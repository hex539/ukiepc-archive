#!/bin/bash

PAGE=3
for i in $(find problems/* -type d -prune | sort) ; do
  ((ENDPAGE=PAGE+1))
  if [ ${i} == 'problems/hybrid' ]
    then
      ((ENDPAGE+=2))
    fi
  pdfjam statements.pdf $((PAGE))-$((ENDPAGE)) -o $i/problem.pdf
  ((PAGE=ENDPAGE+1))
done

