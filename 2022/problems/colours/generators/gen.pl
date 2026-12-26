#!/usr/bin/env perl

use strict;
use warnings;

@ARGV == 1 || die "Usage: $0 n";
my $id = int(shift) || die "Usage: $0 n";

srand $id + 45134513454;
my $dr = rand;
my $dg = $dr + rand;
my $db = $dg + rand;

my $n = 1 + int rand 100000;
if ($id == 5) {
  $n = 1000000;
}
print "$n\n";

for my $i (1 ... $n) {
  my $x = rand $db;
  my $y = ($x < $dr ? 'red' : $x < $dg ? 'green' : 'blue');
  print "$y" . ($i == $n ? "\n" : " ");
}
