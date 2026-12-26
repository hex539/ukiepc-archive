#!/usr/bin/env perl
use strict;
use warnings;

my $n = int(@ARGV? pop @ARGV: 100);

my @word = ();
for my $i (1 ... $n) {
  push @word, (1 + int rand 1000000);
}

print @word . "\n";
print "@word\n";
