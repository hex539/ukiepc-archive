#!/usr/bin/env perl

use strict;
use warnings;

my $n = (shift @ARGV) // 5000;
my $m = (shift @ARGV) // 5000;
print STDERR "Generating for $n x $m...\n";
print "$n $m\n";

for my $i (1 .. $n) {
    my $s = 1 + int rand 1000;
    print "$s" . ($i == $n ? "\n" : " ");
}

for my $i (1 .. $m) {
    my $p = 1 + int rand 1000;
    print "$p" . ($i == $m ? "\n" : " ");
}

for my $i (1 .. $m) {
    my $r = 1 + int rand 1000;
    print "$r" . ($i == $m ? "\n" : " ");
}
