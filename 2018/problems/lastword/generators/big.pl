#!/usr/bin/env perl

use strict;
use warnings;

{
  open STDOUT, '>data/secret/1.in';

  my $s = 'z' x 1000000;
  my $l = length $s;
  print "$s\n";

  my $n = 499990;
  print "$n\n";
  for my $i (1 ... $n) {
    my $j = $l - $i * 2;
    print "1 $j\n";
  }
}
{
  open STDOUT, '>data/secret/1.ans';
  print "zzzzzzzzzzzzzzzzzzzz\n";
}
