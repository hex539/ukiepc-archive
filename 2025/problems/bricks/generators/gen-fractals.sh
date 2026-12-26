#!/bin/bash
set -x
set -e
set -o pipefail

make fractal

./fractal 6830 10 40 30 > ../data/secret/01.in
./fractal 6831 10 41 31 > ../data/secret/02.in
./fractal 6832 10 40 30 > ../data/secret/03.in
./fractal 6833 10 41 31 > ../data/secret/04.in
./fractal 6834 12 40 30 > ../data/secret/05.in
./fractal 6835 12 41 31 > ../data/secret/06.in
./fractal 6834 12 40 30 > ../data/secret/07.in
./fractal 6835 12 41 31 > ../data/secret/08.in
./fractal 6834 15 800 300 > ../data/secret/09.in
./fractal 6835 15 810 310 > ../data/secret/10.in

./fractal 6830 1000 581 581 > ../data/secret/11.in
./fractal 6831 10000 15810 15810 > ../data/secret/12.in
./fractal 6831 100000 10000 10000 > ../data/secret/13.in
./fractal 6832 100000 10000 10000 > ../data/secret/14.in
./fractal 6833 100000 10000 10000 > ../data/secret/15.in
./fractal 6834 100000 10000 10000 > ../data/secret/16.in

./fractal 10001 500000 100000 100000 > ../data/secret/17.in
./fractal 10002 500000 100000 100000 > ../data/secret/18.in
