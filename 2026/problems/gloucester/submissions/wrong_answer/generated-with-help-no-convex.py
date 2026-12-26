#!/usr/bin/env python3
# Note: This code was generated via Gemini.
import sys
import math

def solve():
    input_data = sys.stdin.read().split()
    if not input_data:
        return

    n = int(input_data[0])
    m = int(input_data[1])

    # Find starting pivot (min y, then max x) and perimeter in a single pass
    min_y = float('inf')
    start_x = -float('inf')
    
    first_x = float(input_data[2])
    first_y = float(input_data[3])
    prev_x, prev_y = first_x, first_y
    
    perimeter = 0.0
    idx = 2

    for _ in range(n):
        x = float(input_data[idx])
        y = float(input_data[idx + 1])
        
        # Check starting pivot
        if y < min_y or (y == min_y and x > start_x):
            min_y = y
            start_x = x

        # Accumulate edge length to perimeter
        if idx > 2:
            perimeter += math.hypot(x - prev_x, y - prev_y)
            
        prev_x, prev_y = x, y
        idx += 2

    # Close the polygon loop (last vertex to first vertex)
    perimeter += math.hypot(first_x - prev_x, first_y - prev_y)

    # Calculate full revolutions
    if start_x > m:
        print(0)
    else:
        # Smallest integer k >= 1 such that start_x + k * P > m
        k = int((m - start_x) // perimeter) + 1
        print(max(1, k))

if __name__ == '__main__':
    solve()

