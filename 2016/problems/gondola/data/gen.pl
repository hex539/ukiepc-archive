#!/usr/bin/env perl

use strict;
use warnings;

my $s = 100 + int rand (400 - 100);
my $t = 100 + int rand (720 - 100);
my $g = 100 + int rand (400 - 100);
print "$s $t $g\n";

for my $i (1 ... $s) {
  my $ts = 1 + int rand 1000000;
  print "$ts\n";
}
