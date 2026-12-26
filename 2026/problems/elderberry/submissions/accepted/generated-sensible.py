#!/usr/bin/env python3
# Note: This code was generated via Gemini.
import sys

def solve():
    # Read a, b, c from standard input
    input_data = sys.stdin.read().split()
    if not input_data:
        return
    a = float(input_data[0])
    b = float(input_data[1])
    c = float(input_data[2])
    
    # Calculate the optimal multiplier k
    k = max(a / 12.0, b / 12.0, c / 40.0)
    
    # Calculate the amounts to order
    a_prime = (k - a / 12) * 12
    b_prime = (k - b / 12) * 12
    c_prime = (k - c / 40) * 40
    
    # Print the results with high precision
    print(f"{a_prime:.10f} {b_prime:.10f} {c_prime:.10f}")

if __name__ == '__main__':
    solve()
