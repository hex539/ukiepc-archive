#!/usr/bin/env python3
# Note: This code was generated via Gemini.

import sys
from collections import deque

class Line:
    """Represents a line in the Convex Hull Trick: y = m * x + c"""
    __slots__ = ('m', 'c', 'idx')
    def __init__(self, m, c, idx):
        self.m = m
        self.c = c
        self.idx = idx

    def eval(self, x):
        return self.m * x + self.c

class CHTDequeMax:
    """Manages the upper envelope of lines for finding the maximum value at x."""
    def __init__(self):
        self.dq = deque()

    def add_line(self, m, c, idx):
        # We assume slopes 'm' are added in non-decreasing order.
        while len(self.dq) >= 2:
            l1 = self.dq[-2]
            l2 = self.dq[-1]
            
            # If slopes are equal, only keep the line with the larger intercept
            if l2.m == m:
                if c >= l2.c:
                    self.dq.pop()
                    continue
                else:
                    return
            
            # Check if the intersection of (l2, new_line) is to the left of the intersection of (l1, l2)
            # Since slopes are strictly increasing (l1.m < l2.m < m):
            # (c - l2.c) / (l2.m - m) <= (l2.c - l1.c) / (l1.m - l2.m)
            # Both denominators are negative, so multiplying them keeps the inequality direction:
            if (c - l2.c) * (l1.m - l2.m) <= (l2.c - l1.c) * (l2.m - m):
                self.dq.pop()
            else:
                break
                
        if len(self.dq) == 1:
            l1 = self.dq[0]
            if l1.m == m:
                if c >= l1.c:
                    self.dq.pop()
                else:
                    return
                    
        self.dq.append(Line(m, c, idx))

    def query(self, x):
        if not self.dq:
            return None, -1
        # Since queries 'x' are in increasing order, we can pop outdated lines from the left
        while len(self.dq) >= 2:
            if self.dq[0].eval(x) <= self.dq[1].eval(x):
                self.dq.popleft()
            else:
                break
        best_line = self.dq[0]
        return best_line.eval(x), best_line.idx

def solve():
    # Read all inputs from standard input
    input_data = sys.stdin.read().split()
    if not input_data:
        return
    
    n = int(input_data[0])
    l = int(input_data[1])
    original_speeds = [int(x) for x in input_data[2:2+n]]
    
    # Track original indices to reconstruct the lane assignment
    swimmers = [(original_speeds[i], i) for i in range(n)]
    swimmers.sort(key=lambda x: x[0])
    
    u = [x[0] for x in swimmers]
    
    # DP table and reconstruction tracking
    dp = [[-1] * (l + 1) for _ in range(n + 1)]
    dp[0][0] = 0
    parent = [[-1] * (l + 1) for _ in range(n + 1)]
    
    for j in range(1, l + 1):
        cht = CHTDequeMax()
        for i in range(j, n + 1):
            k = i
            if dp[k-1][j-1] != -1:
                m = u[k-1]
                c = dp[k-1][j-1] - (k-1) * u[k-1]
                cht.add_line(m, c, k-1)
            
            val, idx = cht.query(i)
            if val is not None:
                dp[i][j] = val
                parent[i][j] = idx
                
    max_sum = dp[n][l]
    avg_speed = max_sum / n
    
    # Reconstruct lane assignment for each swimmer
    lane_assignment = [0] * n
    curr_i = n
    curr_j = l
    while curr_j > 0:
        start_idx = parent[curr_i][curr_j]
        # Swimmers from start_idx to curr_i - 1 are in lane curr_j
        for idx in range(start_idx, curr_i):
            orig_idx = swimmers[idx][1]
            lane_assignment[orig_idx] = curr_j
        curr_i = start_idx
        curr_j -= 1
        
    # Output the result with 10 decimal places of accuracy
    print(f"{avg_speed:.10f}")
    print(*(lane_assignment))

if __name__ == '__main__':
    solve()
