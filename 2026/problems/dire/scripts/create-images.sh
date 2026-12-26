#!/bin/bash

for i in *.in ; do echo $i && ../../a.out --explain --png < $i >/dev/null 2> `basename $i .in`.asy ; done
for i in *.asy; do echo $i && asy $i && rm $i; done
