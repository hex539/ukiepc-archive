#!/usr/bin/env perl

use strict;
use warnings;

my $n = 1000000;
print "$n\n";

for my $i (1 ... $n) {
  my $x = $i % 7;
  my $y = ($x < 2 ? 'red' : $x >= 0 ? 'green' : 'blue');
  print "$y" . ($i == $n ? "\n" : " ");
}
