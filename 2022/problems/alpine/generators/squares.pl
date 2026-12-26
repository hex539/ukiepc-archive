#!/usr/bin/env perl

use strict;
use warnings;

@ARGV == 1 || die "Usage: $0 n";
my $id = int(shift) || die "Usage: $0 n";

srand $id + 45134513454;

my $n = 10 + int rand 1500;
if ($id < 10) {
  $n = 5 + int rand 15;
}

my $x0 = -(3 + 6 * int rand $n);
my $y0 = (int rand(2*$x0)) - $x0;

my $x1 = +(3 + 6 * int rand $n);
my $y1 = (int rand(2*$x1)) - $x1;

print "$x0 $y0\n$x1 $y1\n";
print "$n\n";

for my $i (1 ... $n) {
  my $radius = 6 * $i;
  my $h = int rand 10000;

  my @x = (-$radius, -$radius, +$radius, +$radius);
  my @y = (-$radius, +$radius, +$radius, -$radius);
  my @v = ($x[0], $y[0], $x[1], $y[1], $x[2], $y[2], $x[3], $y[3]);

  my $bucket = int rand 2;
  if ($bucket) {
    @v = (
      -$radius, -$radius,
      -$radius-1, -$radius,
      -$radius-1, +$radius+1,
      +$radius+1, +$radius+1,
      +$radius+1, -$radius,
      +$radius, -$radius,
      +$radius, +$radius,
      -$radius, +$radius);
  }

  my $hn = @v / 2;
  print "$hn $h @v\n";
}

