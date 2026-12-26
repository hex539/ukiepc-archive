#!/bin/bash

from=$(dirname $0)

perl $from/simple.pl 123345134 20 5 true > secret/01.in
perl $from/simple.pl 34534636 10 40 true > secret/02.in
perl $from/simple.pl 564572 10 40 true > secret/03.in
perl $from/simple.pl 22222 1000 4000 false > secret/04.in
perl $from/simple.pl 13131 1000 4000 true > secret/05.in
# 06 is a manual case
# 07 is a manual case with answer=0
