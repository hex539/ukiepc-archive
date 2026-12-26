#!/usr/bin/env perl

use strict;
use warnings;

my $n = 100;
my $m = 8;

my @c = ();
for my $i (1 ... $n) {
  my $w = int rand 60;
  if ($i % 4 == 0) {
    $w = 0;
  }
  my $s = $w + (int rand 9) + ($i % 5 == 1 ? 15 : 3);
  if ($s > 1000000) {
    $s = 1000000;
  }
  if ($s < 1) {
    $s = 1;
  }
  push @c, "$w $s";
}
print "$n\n";
for my $i (@c) {
  print "$i\n";
}

my @b = ();
for my $i (1 ... $m) {
  my $h = 50 + $i * 3;
  push @b, $h;
}
print "$m\n@b\n";
