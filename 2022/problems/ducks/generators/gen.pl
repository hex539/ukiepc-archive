#!/usr/bin/env perl

use strict;
use warnings;

@ARGV == 1 || die "Usage: $0 n";
my $id = int(shift) || die "Usage: $0 n";
srand $id + 4513451345;

my $n;
if ($id <= 10) {
  $n = 3 + int rand 59;
} else {
  $n = 3 + int rand 99997;
}
my @x = (1 ... $n);
my @y = (1 ... $n);

for my $i (0 ... $n-2) {
  my $j = $i + (int rand($n-$i));
  ($x[$i], $x[$j]) = ($x[$j], $x[$i]);
  ($y[$i], $y[$j]) = ($y[$j], $y[$i]);
}

print "$n\n";
print "@x\n";
print "@y\n";
