#!/usr/bin/env perl

my $n = shift @ARGV // 501 + int rand 500;
my $s = join '', map {chr((ord 'a') + (int rand 26))} (1 .. $n);
print "$s\n";
