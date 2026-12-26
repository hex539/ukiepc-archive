#!/usr/bin/env perl

use strict;
use warnings;

my $n = int(shift // die "Usage $0 1000");

for my $i (1 ... $n) {
  print "a";
}
print "\n";

for my $i (1 ... 26) {
  print "1" . ($i == 26 ? "\n" :  " ");
}

my $m = int(sqrt $n) + 1;
$m = $n if $m >= $n;
if ($n <= 1000 && $m <= $n) {
  $m = $n;
}
print "$m\n";

my $word = '';
for my $i (1 ... $m) {
  $word .= 'a';
  print "$word\n";
}
