#!/usr/bin/env perl

use strict;
use warnings;

while (1) {
    my @p = map {-400 + int rand 801} (1 .. 6);
    my @q = map {-400 + int rand 801} (1 .. 6);
    if ($p[0] == $q[0] && $p[1] == $q[1] && $p[2] == $q[2]
        || $p[2] == $q[2] && $p[3] == $q[3] && $p[4] == $q[4]) {
        next;
    }
    print "@p\n@q\n";
    last;
}
