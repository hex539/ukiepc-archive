#!/usr/bin/env perl

use strict;
use warnings;

my $n = pop @ARGV // 2000;
print STDERR "n = $n\n";

my @names = ('0','1','2','4','8','16');
my @notes = map {$names[int rand 6]} 1 .. $n;

print "$n\n@notes\n";
