#!/usr/bin/env perl

use strict;
use warnings;

print "0 0\n";
print "1000000 0\n";
print "0 1000000\n";

my $n = 12;
print "$n\n";

for my $tree (1 .. $n) {
  my $radius = 75200 + int(rand 4100);
  printf "%d%s", $radius, ($tree == $n ? "\n": " ");
}
