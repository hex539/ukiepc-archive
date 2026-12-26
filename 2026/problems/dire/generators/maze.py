#!/usr/bin/env python3
"""
Random Maze Generator as a Simple Closed Polygon in Counter-Clockwise (CCW) Order.

Features:
- Spanning-tree based maze generation (Randomized DFS) ensuring a simply connected region.
- Traces outer boundary in counter-clockwise winding order.
- Simplifies collinear vertices.
- Randomly perturbs vertices by scaling up coordinates to avoid self-intersections.
- Selects two random distinct 1-indexed vertices as start (A) and end (B).
- Outputs in the specified format:
    N A B
    x y
    ...
"""

import sys
import random


def print_help_and_exit(exit_code=1):
    help_message = f"""Usage: {sys.argv[0]} <num_vertices> [seed] [options]

Arguments:
  num_vertices   Target number of vertices in the final polygon (required, integer)
  seed           Seed for random number generator (optional, integer or string)

Options:
  --perturb      Perturb vertices slightly at random (default: enabled)
  --no-perturb   Disable perturbation (keep orthogonal grid alignment)
  --scale S      Integer scale factor applied before perturbation (default: 10)
  -h, --help     Show this help message and exit

Examples:
  {sys.argv[0]} 2000
  {sys.argv[0]} 2000 42
  {sys.argv[0]} 2000 42 --no-perturb
"""
    sys.stderr.write(help_message)
    sys.exit(exit_code)


def trace_boundary(squares):
    """
    Traces the outer boundary of a union of unit squares on an integer grid.
    Walks in counter-clockwise (CCW) order, keeping the interior to the left.
    """
    edges = {}
    for u, v in squares:
        # Bottom edge: (u, v) -> (u+1, v)
        if (u, v - 1) not in squares:
            edges[(u, v)] = (u + 1, v)
        # Right edge: (u+1, v) -> (u+1, v+1)
        if (u + 1, v) not in squares:
            edges[(u + 1, v)] = (u + 1, v + 1)
        # Top edge: (u+1, v+1) -> (u, v+1)
        if (u, v + 1) not in squares:
            edges[(u + 1, v + 1)] = (u, v + 1)
        # Left edge: (u, v+1) -> (u, v)
        if (u - 1, v) not in squares:
            edges[(u, v + 1)] = (u, v)

    # Start from bottom-leftmost vertex to guarantee tracing the outer boundary
    start = min(edges.keys())
    curr = start
    path = []
    while True:
        path.append(curr)
        curr = edges[curr]
        if curr == start:
            break
    return path


def generate_maze_squares(W, H):
    """
    Generates unit squares representing a grid maze of size W x H
    using a randomized DFS spanning tree.
    """
    visited = set()
    stack = [(0, 0)]
    visited.add((0, 0))
    tree_edges = []

    while stack:
        cx, cy = stack[-1]
        neighbors = []
        for dx, dy in [(-1, 0), (1, 0), (0, -1), (0, 1)]:
            nx, ny = cx + dx, cy + dy
            if 0 <= nx < W and 0 <= ny < H and (nx, ny) not in visited:
                neighbors.append((nx, ny))
        if neighbors:
            nx, ny = random.choice(neighbors)
            visited.add((nx, ny))
            tree_edges.append(((cx, cy), (nx, ny)))
            stack.append((nx, ny))
        else:
            stack.pop()

    squares = set()
    # Cells are represented as 2x2 blocks of unit squares
    for x in range(W):
        for y in range(H):
            for dx in (0, 1):
                for dy in (0, 1):
                    squares.add((3 * x + dx, 3 * y + dy))

    # Corridors are 2x1 or 1x2 blocks of unit squares connecting adjacent cells
    for (u1, v1), (u2, v2) in tree_edges:
        if u1 == u2:
            # Vertical corridor
            y_min = min(v1, v2)
            squares.add((3 * u1, 3 * y_min + 2))
            squares.add((3 * u1 + 1, 3 * y_min + 2))
        else:
            # Horizontal corridor
            x_min = min(u1, u2)
            squares.add((3 * x_min + 2, 3 * v1))
            squares.add((3 * x_min + 2, 3 * v1 + 1))

    return squares


def simplify_polygon(path):
    """
    Removes collinear consecutive vertices from an axis-aligned polygon.
    """
    if len(path) < 3:
        return path
    simplified = []
    n = len(path)
    for i in range(n):
        p1 = path[i - 1]
        p2 = path[i]
        p3 = path[(i + 1) % n]
        # Three consecutive vertices are collinear iff they share the same x or y
        if (p1[0] == p2[0] == p3[0]) or (p1[1] == p2[1] == p3[1]):
            continue
        simplified.append(p2)
    return simplified


def perturb_polygon(path, scale=10, max_perturb=1):
    """
    Scales the polygon by `scale` and perturbs each vertex by integer offsets in
    [-max_perturb, max_perturb].
    
    Proof of non-intersection:
    - Minimum distance between non-incident edges on unscaled grid is >= 1.
    - Scaled distance >= scale (e.g., 10).
    - Maximum vertex movement is sqrt(2) * max_perturb (approx 1.41 for max_perturb=1).
    - Maximum reduction in separation between non-incident segments is 2 * sqrt(2) * max_perturb (approx 2.83).
    - Remaining distance >= 10 - 2.83 = 7.17 > 0, preventing any edge crossings.
    """
    perturbed = []
    n = len(path)
    for i in range(n):
        x, y = path[i]
        sx = x * scale
        sy = y * scale
        
        # Pick perturbation that avoids making 3 consecutive vertices collinear
        while True:
            dx = random.randint(-max_perturb, max_perturb)
            dy = random.randint(-max_perturb, max_perturb)
            candidate = (sx + dx, sy + dy)
            
            # Check collinearity with predecessor and successor (if already placed)
            if len(perturbed) >= 2:
                p1 = perturbed[-2]
                p2 = perturbed[-1]
                cross = (p2[0] - p1[0]) * (candidate[1] - p2[1]) - (p2[1] - p1[1]) * (candidate[0] - p2[0])
                if cross == 0:
                    continue
            perturbed.append(candidate)
            break

    # Final wrap-around collinearity check
    final_path = []
    for i in range(n):
        p1 = perturbed[i - 1]
        p2 = perturbed[i]
        p3 = perturbed[(i + 1) % n]
        cross = (p2[0] - p1[0]) * (p3[1] - p2[1]) - (p2[1] - p1[1]) * (p3[0] - p2[0])
        if cross != 0:
            final_path.append(p2)

    return final_path


def compute_signed_area(poly):
    """Computes the 2x signed area of the polygon to verify CCW winding."""
    n = len(poly)
    area = 0
    for i in range(n):
        x1, y1 = poly[i]
        x2, y2 = poly[(i + 1) % n]
        area += x1 * y2 - x2 * y1
    return area


def main():
    args = sys.argv[1:]
    if not args or "-h" in args or "--help" in args:
        print_help_and_exit(0 if ("-h" in args or "--help" in args) else 1)

    # Parse options and positional arguments
    do_perturb = True
    scale = 10
    positional_args = []

    i = 0
    while i < len(args):
        arg = args[i]
        if arg == "--perturb":
            do_perturb = True
        elif arg == "--no-perturb":
            do_perturb = False
        elif arg == "--scale":
            i += 1
            if i >= len(args):
                sys.stderr.write("Error: --scale requires an integer argument.\n")
                sys.exit(1)
            scale = int(args[i])
        else:
            positional_args.append(arg)
        i += 1

    if len(positional_args) < 1:
        sys.stderr.write("Error: Number of vertices argument is required.\n")
        print_help_and_exit(1)

    try:
        num_vertices = int(positional_args[0])
        if num_vertices < 4:
            raise ValueError
    except ValueError:
        sys.stderr.write("Error: Number of vertices must be an integer >= 4.\n")
        sys.exit(1)

    seed = None
    if len(positional_args) >= 2:
        try:
            seed = int(positional_args[1])
        except ValueError:
            seed = positional_args[1]

    if seed is not None:
        random.seed(seed)

    # Estimate grid dimensions W x H
    # Empirically, simplified orthogonal vertices ~= 1.38 * W * H
    target_cells = num_vertices / 1.38
    if target_cells < 4:
        W, H = 2, 2
    else:
        W = max(2, int(target_cells ** 0.5))
        H = max(2, round(target_cells / W))

    # 1. Generate spanning tree maze
    squares = generate_maze_squares(W, H)

    # 2. Trace CCW boundary
    raw_path = trace_boundary(squares)

    # 3. Simplify collinear vertices
    simplified = simplify_polygon(raw_path)

    # 4. Optional perturbation via scaling
    if do_perturb:
        polygon = perturb_polygon(simplified, scale=scale, max_perturb=max(1, scale // 10))
    else:
        polygon = simplified

    # Ensure CCW winding order (reverse if clockwise)
    if compute_signed_area(polygon) < 0:
        polygon.reverse()

    N = len(polygon)

    # 5. Choose two random distinct vertices (1-indexed)
    A = random.randint(1, N)
    B = random.randint(1, N)
    while B == A:
        B = random.randint(1, N)

    # Output to stdout in required format
    sys.stdout.write(f"{N} {A} {B}\n")
    for x, y in polygon:
        sys.stdout.write(f"{x} {y}\n")


if __name__ == "__main__":
    main()

