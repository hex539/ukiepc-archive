#!/usr/bin/env perl

use strict;
use warnings;

my ($n, $h) = split /\s+/, <>;
my $pl = 700 - 100;
my $ph = 700 - $h;

print <<HTML;
<!DOCTYPE html>
<html>
  <body>
    <svg width="300" height="700">
      <line x1="0" y1="$pl" x2="300" y2="$pl" style="stroke:gray" />
      <line x1="0" y1="$ph" x2="300" y2="$ph" style="stroke:blue" />
HTML

while (<>) {
  my ($x, $y, $colour, $value) = split /\s+/, $_;
  my $py = 700 - $y;
  print <<HTML;
      <circle cx="$x" cy="$py" r="3" stroke="black" stroke-width="2" fill="$colour" />
      <circle cx="$x" cy="$py" r="100" stroke="none" fill="rgba(0,0,0,0.1)" />
      <text x="${\($x+1)}" y="${\($py+15)}" fill="black">$value</text>
HTML
}

print <<HTML;
    </svg>
  </body>
</html>
HTML

