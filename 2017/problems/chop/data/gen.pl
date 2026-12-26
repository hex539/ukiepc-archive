#!/usr/bin/env perl

use strict;
use warnings;

my $n = 2 + int rand 9;
print "$n\n";

my @v = map {1 + int rand 500} (1 .. $n);
print "@v\n";

my $h = 1 + int rand 3000;
print "$h\n";
