#!/usr/bin/env perl

use strict;
use warnings;

my $r = 400;
my $c = 400;
print "$c $r\n";

my $car_r = 2 + int rand ($r-2);
my $car_c = 2 + int rand ($c-2);

for my $i (1 .. $r) {
    for my $j (1 .. $c) {
        my $sym = ('c', 'c', 'D', '#')[int rand 4];
        if ($i == $car_r && $j == $car_c) {
            $sym = 'c';
        }
        elsif ($i == 1 || $j == 1 || $i == $r || $j == $c) {
          if ($i + $j <= 3) {
            $sym = 'D';
          } else {
            $sym = '#';
          }
        }
        elsif (($i % 2) == 1 && $j > 1
            || ($i % 4) == 0 && $j+1 == $c
            || ($i % 4) == 2 && $j == 2) {
          $sym = 'c';
        }
        else {
          $sym = 'D';
        }
        print "$sym";
    }
    print "\n";
}

print "$car_c $car_r\n";
