#!/usr/bin/env perl

use strict;
use warnings;

my $n = 100000;
print "$n\n";

for my $i (1 ... $n) {
  my $g = $i % 2;
  my $p = 1 + (int rand ($i));
  print "$g $p\n";
}
