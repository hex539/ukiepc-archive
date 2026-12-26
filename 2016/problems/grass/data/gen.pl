#!/usr/bin/env perl

use strict;
use warnings;

my $p = rand 100;
my $n = 1 + int rand 10;

printf "\%.8f\n", $p;
print "$n\n";

for my $i (1 .. $n) {
    my $w = rand 100;
    my $l = rand 100;
    printf "\%.8f \%.8f\n", $w, $l;
}
