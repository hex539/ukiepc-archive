#!/bin/bash
# This generates 09-tangled-comp using blur from the same directory as
# this script.

(
	N=99
	R=1000
	C=1000

	echo "$N $R $C"
	for ((y=0; y<N/2; y++)); do
		for ((x=0; x<C; x++)); do echo -n . ; done
		echo
	done
	for ((y=0; y<R-N+1; y++)); do
		for ((x=0; x<N/2; x++)); do echo -n . ; done
		if [ $((y%2)) -eq 0 ]; then
			for ((x=0; x<C-N+1; x++)); do echo -n '#' ; done
		else
			[ $((y%4)) -eq 1 ] && echo -n '#'
			for ((x=0; x<C-N; x++)); do echo -n '.' ; done
			[ $((y%4)) -eq 3 ] && echo -n '#'
		fi
		for ((x=0; x<N/2; x++)); do echo -n . ; done
		echo
	done
	for ((y=0; y<N/2; y++)); do
		for ((x=0; x<C; x++)); do echo -n . ; done
		echo
	done

) | sed 's/\./0000 /g;s/#/FFFF /g' | sed 's/ $//' | `dirname $0`/blur
