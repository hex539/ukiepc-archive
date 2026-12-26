#!/bin/bash

shopt -s nullglob

if [ "$#" -ne 0 ]
  then
    problems="$@"
  else
    problems="$(for i in ./problems/* ; do basename "$i" ; done)"
  fi

# Clear any existing data
rm -rf packages/samples
mkdir -p packages/samples

for problem in $problems
  do
    mkdir -p packages/samples/"$problem"
    cp -r ./problems/"$problem"/data/sample/*.{in,ans} ./packages/samples/"$problem"/
  done

( cd ./packages/samples && zip -r ../samples.zip ./* )
exit 0
