#!/usr/bin/env perl

use strict;
use warnings;

while (1) {
  my $a = 1 + rand 999999;
  my $b = 1 + rand 999999;
  continue if (abs($a - $b) <= 1e-6);
  printf "%.10f\n%.10f\n", $a, $b;
  exit 0;
}
