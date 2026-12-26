#!/usr/bin/env python3
import random

def generate_random_valid(n):
    """Generates a valid, solvable grid using a spanning in-tree construction."""
    N = n * n
    def get_rc(v):
        return v // n, v % n
    
    # Generate a random spanning tree directed towards a terminal E
    E = random.randint(0, N - 1)
    parent = {}
    
    # Wilson's or basic randomized tree builder to construct an in-tree rooted at E
    in_tree = {E}
    adj_deltas = [(-1, 0, 'u'), (1, 0, 'd'), (0, -1, 'l'), (0, 1, 'r')]
    opp_dir = {'u': 'd', 'd': 'u', 'l': 'r', 'r': 'l'}
    
    grid_dirs = {}
    
    # Ensure there exists a valid predecessor p for E
    # p must be a neighbor of E such that step p -> E is in the direction of grid_dirs[E]
    er, ec = get_rc(E)
    valid_p_candidates = []
    for dr, dc, d_char in adj_deltas:
        pr, pc = er - dr, ec - dc
        if 0 <= pr < n and 0 <= pc < n:
            valid_p_candidates.append((pr, pc, d_char))
            
    p_row, p_col, e_dir = random.choice(valid_p_candidates)
    P = p_row * n + p_col
    grid_dirs[E] = e_dir
    grid_dirs[P] = e_dir
    
    parent[P] = E
    in_tree.add(P)
    
    # Attach remaining nodes to the tree
    nodes = list(range(N))
    random.shuffle(nodes)
    for u in nodes:
        if u in in_tree:
            continue
        curr = u
        path = [curr]
        while curr not in in_tree:
            cr, cc = get_rc(curr)
            # Find a random valid grid neighbor
            neighbors = []
            for dr, dc, d_char in adj_deltas:
                nr, nc = cr + dr, cc + dc
                if 0 <= nr < n and 0 <= nc < n:
                    neighbors.append((nr * n + nc, d_char))
            next_node, d_char = random.choice(neighbors)
            parent[curr] = next_node
            grid_dirs[curr] = d_char
            curr = next_node
            path.append(curr)
            
        # Add the path into the spanning tree
        for node in path:
            in_tree.add(node)
            
    # Compile the grid map representation
    grid = []
    for r in range(n):
        row_str = ""
        for c in range(n):
            row_str += grid_dirs[get_id := (r * n + c)]
        grid.append(row_str)
        
    start_r, start_c = get_rc(random.randint(0, N - 1))
    return n, start_r + 1, start_c + 1, grid

def print_test_case(n, r, c, grid):
    print(n)
    print(f"{r} {c}")
    for row in grid:
        print(row)

if __name__ == '__main__':
    # Generate a medium sized solvable sample
    n, r, c, grid = generate_random_valid(n=100)
    print_test_case(n, r, c, grid)
