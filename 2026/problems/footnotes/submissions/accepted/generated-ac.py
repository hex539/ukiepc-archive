#!/usr/bin/env python3
# Note: This code was generated via Gemini.
import sys

def solve_footnotes():
    # Read the run-on string from standard input
    s = sys.stdin.read().strip()
    if not s:
        return
        
    n = len(s)
    # Maximum possible number of parenthesized expressions is n // 2 + 2
    max_nodes = n // 2 + 2
    
    # Pre-allocate parallel arrays for fast node attribute access
    parent = [-1] * max_nodes
    start_idx = [-1] * max_nodes
    end_idx = [-1] * max_nodes
    letter_count = [0] * max_nodes
    subtree_letter_count = [0] * max_nodes
    children = [[] for _ in range(max_nodes)]
    
    curr_node = 0
    next_node_id = 1
    all_nodes = []
    
    # 1. Parse parenthesized expressions and count letters
    for i, char in enumerate(s):
        if char == '(':
            node_id = next_node_id
            next_node_id += 1
            
            parent[node_id] = curr_node
            start_idx[node_id] = i
            children[curr_node].append(node_id)
            all_nodes.append(node_id)
            
            curr_node = node_id
        elif char == ')':
            end_idx[curr_node] = i
            curr_node = parent[curr_node]
        else:
            letter_count[curr_node] += 1
            
    start_idx[0] = -1
    end_idx[0] = n
    
    # 2. Compute subtree letter counts bottom-up
    for node_id in reversed(all_nodes):
        sc = letter_count[node_id]
        for child_id in children[node_id]:
            sc += subtree_letter_count[child_id]
        subtree_letter_count[node_id] = sc
        
    sc = letter_count[0]
    for child_id in children[0]:
        sc += subtree_letter_count[child_id]
    subtree_letter_count[0] = sc
    
    L = subtree_letter_count[0]
    if L % 3 != 0:
        print("impossible")
        return
    K = L // 3
    
    fn1_node, fn2_node = -1, -1
    
    # Case 1: Check for disjoint nodes with subtree count equal to K
    nodes_K = [node_id for node_id in all_nodes if subtree_letter_count[node_id] == K]
    if len(nodes_K) >= 2:
        min_end = float('inf')
        best_x = -1
        for y in nodes_K:
            if min_end < start_idx[y]:
                fn1_node = best_x
                fn2_node = y
                break
            if end_idx[y] < min_end:
                min_end = end_idx[y]
                best_x = y
                
    nested_case = False
    # Case 2: Check for nested nodes (ancestor of count 2K and descendant of count K)
    if fn1_node == -1:
        path = [0]
        active_2K = []
        if subtree_letter_count[0] == 2 * K:
            active_2K.append(0)
            
        for node_id in all_nodes:
            while path and path[-1] != parent[node_id]:
                popped = path.pop()
                if subtree_letter_count[popped] == 2 * K:
                    active_2K.pop()
                    
            if subtree_letter_count[node_id] == K and active_2K:
                fn1_node = active_2K[-1]
                fn2_node = node_id
                nested_case = True
                break
                
            path.append(node_id)
            if subtree_letter_count[node_id] == 2 * K:
                active_2K.append(node_id)
                
    if fn1_node == -1:
        print("impossible")
        return
        
    # 3. Reconstruct output strings using fast O(1) string slicing
    if nested_case:
        # fn1_node is the ancestor, fn2_node is the descendant
        main_text = s[0 : start_idx[fn1_node]] + "[1]" + s[end_idx[fn1_node] + 1 :]
        fn1_text = s[start_idx[fn1_node] + 1 : start_idx[fn2_node]] + "[2]" + s[end_idx[fn2_node] + 1 : end_idx[fn1_node]]
        fn2_text = s[start_idx[fn2_node] + 1 : end_idx[fn2_node]]
    else:
        # Disjoint case: order by start index to maintain correct [1] and [2] labeling
        if start_idx[fn1_node] > start_idx[fn2_node]:
            fn1_node, fn2_node = fn2_node, fn1_node
        main_text = s[0 : start_idx[fn1_node]] + "[1]" + s[end_idx[fn1_node] + 1 : start_idx[fn2_node]] + "[2]" + s[end_idx[fn2_node] + 1 :]
        fn1_text = s[start_idx[fn1_node] + 1 : end_idx[fn1_node]]
        fn2_text = s[start_idx[fn2_node] + 1 : end_idx[fn2_node]]
        
    print(main_text)
    print(f"[1] {fn1_text}")
    print(f"[2] {fn2_text}")

if __name__ == '__main__':
    solve_footnotes()

