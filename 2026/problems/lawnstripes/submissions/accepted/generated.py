#!/usr/bin/env python3
# Note: This code was generated via Gemini.
import sys

def solve():
    # Read all tokens from standard input
    input_data = sys.stdin.read().split()
    if not input_data:
        return
    
    n = int(input_data[0])
    r0 = int(input_data[1]) - 1  # 0-indexed
    c0 = int(input_data[2]) - 1  # 0-indexed
    
    g = input_data[3:3+n]
    
    DR = [0, 0, -1, 1]      # l, r, u, d
    DC = [-1, 1, 0, 0]
    CH = ['l', 'r', 'u', 'd']
    OPP = [1, 0, 3, 2]      # Opposites: l<->r, u<->d
    
    def di(char):
        if char == 'l': return 0
        if char == 'r': return 1
        if char == 'u': return 2
        return 3

    N = n * n
    def get_id(r, c):
        return r * n + c

    # Create target functional graph f(v)
    dir_of = [0] * N
    f = [-1] * N
    
    for r in range(n):
        for c in range(n):
            v = get_id(r, c)
            d = di(g[r][c])
            dir_of[v] = d
            nr, nc = r + DR[d], c + DC[d]
            if 0 <= nr < n and 0 <= nc < n:
                f[v] = get_id(nr, nc)

    def pred(v):
        r, c = v // n, v % n
        d = dir_of[v]
        pr, pc = r - DR[d], c - DC[d]
        return get_id(pr, pc) if (0 <= pr < n and 0 <= pc < n) else -1

    def ok_term(v):
        p = pred(v)
        return p >= 0 and f[p] == v

    # Count how many cells point off-grid
    off_grid_nodes = [v for v in range(N) if f[v] < 0]
    if len(off_grid_nodes) > 1:
        print("impossible")
        return

    E = -1
    if len(off_grid_nodes) == 1:
        # If there is an off-grid node, it must be E
        candidate = off_grid_nodes[0]
        if ok_term(candidate):
            E = candidate
    else:
        # E must lie on a cycle. Let's find all cycle nodes.
        state = [0] * N  # 0: unvisited, 1: visiting, 2: fully visited
        pos = [-1] * N
        on_cyc = [False] * N
        
        for s in range(N):
            if state[s] != 0:
                continue
            path = []
            v = s
            while state[v] == 0:
                state[v] = 1
                pos[v] = len(path)
                path.append(v)
                v = f[v]
            if state[v] == 1:
                # Found a cycle, mark cycle nodes
                for u in path[pos[v]:]:
                    on_cyc[u] = True
            for u in path:
                state[u] = 2
                
        # Find any node on a cycle that can act as a valid terminal E
        for v in range(N):
            if on_cyc[v] and ok_term(v):
                E = v
                break

    if E < 0:
        print("impossible")
        return

    # Build the spanning in-tree of parents (nodes whose out-edge f points to v)
    ch = [[] for _ in range(N)]
    for v in range(N):
        if v != E and f[v] >= 0:
            ch[f[v]].append(v)

    # Verify if all N nodes can reach E (a single connected component)
    vis = [False] * N
    stk = [E]
    vis[E] = True
    visited_count = 1
    while stk:
        curr = stk.pop()
        for child in ch[curr]:
            if not vis[child]:
                vis[child] = True
                visited_count += 1
                stk.append(child)

    if visited_count != N:
        print("impossible")
        return

    # Ensure E's predecessor p is visited last during our Euler tour
    p = pred(E)
    p_idx = ch[E].index(p)
    ch[E][p_idx], ch[E][-1] = ch[E][-1], ch[E][p_idx]

    steps = []
    
    # 1. Climb from start node (r0, c0) to E
    cur = get_id(r0, c0)
    while cur != E:
        steps.append(dir_of[cur])
        cur = f[cur]

    # 2. Perform an iterative, stack-based Euler Tour starting from E
    idx = [0] * N
    stk = [E]
    while stk:
        v = stk[-1]
        if idx[v] < len(ch[v]):
            child = ch[v][idx[v]]
            idx[v] += 1
            steps.append(OPP[dir_of[child]])  # Move down: v -> child
            stk.append(child)
        else:
            stk.pop()
            if stk:
                parent = stk[-1]
                steps.append(dir_of[v])  # Last exit back up: v -> parent

    # 3. RLE Compress consecutive matching steps into final moves
    moves = []
    if steps:
        curr_dir = steps[0]
        curr_len = 1
        for step in steps[1:]:
            if step == curr_dir:
                curr_len += 1
            else:
                moves.append((curr_len, CH[curr_dir]))
                curr_dir = step
                curr_len = 1
        moves.append((curr_len, CH[curr_dir]))

    # Print the moves
    print(len(moves))
    for dist, d_char in moves:
        print(f"{dist} {d_char}")

if __name__ == '__main__':
    solve()

