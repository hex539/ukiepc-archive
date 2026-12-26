#!/usr/bin/env perl

use strict;
use warnings;

@ARGV == 1 || die "Usage: $0 n";
my $id = int(shift) || die "Usage: $0 n";

srand $id + 45134513454;
my $density = rand;

my $rows = 3 + int rand 97;
my $cols = 3 + int rand 97;
print "$rows $cols\n";

for my $i (1 ... $rows) {
  my $row = '';
  for my $j (1 ... $cols) {
    $row .= (rand() < $density ? 'x' : '.');
  }
  print "$row\n";
}

