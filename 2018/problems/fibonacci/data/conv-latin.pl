#!/usr/bin/env perl
use strict;
use warnings;

my $n = int(@ARGV? $ARGV[0]: 100);
my $letters = <STDIN>;
chomp $letters;

my @word = ();
for my $i (split '', $letters) {
  push @word, ord $i;
}

print @word . "\n";
print "@word\n";
