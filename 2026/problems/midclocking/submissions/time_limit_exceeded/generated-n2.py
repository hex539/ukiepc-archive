#!/usr/bin/env python3
# Note: This code was generated via Gemini.
import sys

def solve():
    input_data = sys.stdin.read().split()
    if not input_data:
        return

    t = int(input_data[0])
    s = int(input_data[1])
    durations = sorted(int(x) for x in input_data[2:2 + t])

    max_blocks = s - t + 1
    min_scaled_time = float('inf')

    # Iterate over all valid pairs of (c1, c2)
    for c1 in range(t + 1):
        for c2 in range(0, t - c1 + 1, 2):
            c3 = t - c1 - c2

            if c2 == 0 and c3 > 0:
                continue

            if c1 + (c2 // 2) > max_blocks:
                continue

            current_v = 0
            if c3 > 0:
                current_v = max(current_v, 10 * durations[c3 - 1])
            if c2 > 0:
                current_v = max(current_v, 5 * durations[c3 + c2 - 1])
            if c1 > 0:
                current_v = max(current_v, 3 * durations[t - 1])

            if current_v < min_scaled_time:
                min_scaled_time = current_v

    print(f"{min_scaled_time / 3.0:.9f}")

if __name__ == '__main__':
    solve()
