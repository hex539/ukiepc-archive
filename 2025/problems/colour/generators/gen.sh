#!/bin/bash

COLS="RED ORANGE YELLOW GREEN BLUE VIOLET"

CNT=0
for C1 in $COLS; do
    for C2 in $COLS; do
        if [[ "$C1" == "$C2" || "$C1" == "BLUE" && "$C2" == "RED" ]]; then
            echo "skip $C1 $C2"
        else
            CNT=$((CNT+1))
            echo "$C1" > $CNT.in
            echo "$C2" >> $CNT.in
            java colour_mb < $CNT.in > $CNT.ans
            echo "done $C1 $C2"
        fi
    done
done
