#!/usr/bin/env perl

use strict;
use warnings;

srand 15345345435;

sub rndlet {
  return ('a' ... 'z')[int rand 26];
}

for my $tc (2 ... 20) {
  {
    open STDOUT, ">secret/$tc.in";

    my $l = 100000;
    for my $i (1 ... $l) {
      print rndlet;
    }
    print "\n";

    my $n = $l / 4;
    print "$n\n";
    my $s = 0;
    my $c = $l;
    for my $i (1 ... $n) {
      $c -= 1;
      if (int rand 2) {
        print "0 $c\n";
      } else {
        $s += 1;
        print "1 $c\n";
      }
    }
  }
}
