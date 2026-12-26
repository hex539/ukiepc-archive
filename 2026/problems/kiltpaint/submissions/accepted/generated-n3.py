#!/usr/bin/env python3
# Note: This code was generated via Gemini.
import sys
from collections import deque

def solve():
    input_data = sys.stdin.read().split()
    if not input_data:
        return
        
    N = int(input_data[0])
    M = int(input_data[1])
    A = input_data[2:2+N]
    
    # 1. Compress identical rows
    row_to_id = {}
    id_to_row = {}
    id_to_row_indices = {}
    for i, row in enumerate(A):
        if row not in row_to_id:
            rid = len(row_to_id)
            row_to_id[row] = rid
            id_to_row[rid] = row
            id_to_row_indices[rid] = []
        id_to_row_indices[row_to_id[row]].append(i)
        
    # 2. Compress identical columns
    cols = ["".join(A[i][j] for i in range(N)) for j in range(M)]
    col_to_id = {}
    id_to_col = {}
    id_to_col_indices = {}
    for j, col in enumerate(cols):
        if col not in col_to_id:
            cid = len(col_to_id)
            col_to_id[col] = cid
            id_to_col[cid] = col
            id_to_col_indices[cid] = []
        id_to_col_indices[col_to_id[col]].append(j)
        
    U_R = len(id_to_row)
    U_C = len(id_to_col)
    
    best_cost = float('inf')
    best_seq = []

    # Helper to check cycles and build sequence given a valid setup
    def get_topo_sort(nodes_R, nodes_C, adj_R, adj_C, in_deg_R, in_deg_C):
        Q = deque()
        for rid in nodes_R:
            if in_deg_R[rid] == 0: Q.append(('R', rid))
        for cid in nodes_C:
            if in_deg_C[cid] == 0: Q.append(('C', cid))
            
        sorted_nodes = []
        while Q:
            ntype, nid = Q.popleft()
            sorted_nodes.append((ntype, nid))
            if ntype == 'R':
                for cid in adj_R[nid]:
                    in_deg_C[cid] -= 1
                    if in_deg_C[cid] == 0: Q.append(('C', cid))
            else:
                for rid in adj_C[nid]:
                    in_deg_R[rid] -= 1
                    if in_deg_R[rid] == 0: Q.append(('R', rid))
                    
        if len(sorted_nodes) == len(nodes_R) + len(nodes_C):
            return sorted_nodes
        return None

    # ==========================================
    # CASE 1: All Rows are Stroked (Base = Column)
    # ==========================================
    for v_cid in range(U_C):
        v_col_str = id_to_col[v_cid]
        is_valid = True
        K = 0
        stroked_cids = {} 
        
        for cid in range(U_C):
            if cid == v_cid: continue
            col_str = id_to_col[cid]
            diffs = set()
            
            for char_c, char_v in zip(col_str, v_col_str):
                if char_c != char_v:
                    diffs.add(char_c)
                    if len(diffs) > 1: break
                    
            if len(diffs) > 1:
                is_valid = False
                break
            if len(diffs) == 1:
                X_c = diffs.pop()
                stroked_cids[cid] = X_c
                K += len(id_to_col_indices[cid])
                
        if is_valid:
            nodes_R = list(range(U_R))
            nodes_C = list(stroked_cids.keys())
            adj_R = {rid: [] for rid in nodes_R}
            adj_C = {cid: [] for cid in nodes_C}
            in_deg_R = {rid: 0 for rid in nodes_R}
            in_deg_C = {cid: 0 for cid in nodes_C}
            
            for rid in nodes_R:
                V_r = v_col_str[id_to_row_indices[rid][0]]
                for cid in nodes_C:
                    X_c = stroked_cids[cid]
                    if V_r == X_c: continue
                    actual_cell = id_to_col[cid][id_to_row_indices[rid][0]]
                    
                    if actual_cell == X_c:
                        adj_R[rid].append(cid)
                        in_deg_C[cid] += 1
                    else:
                        adj_C[cid].append(rid)
                        in_deg_R[rid] += 1
                        
            sorted_nodes = get_topo_sort(nodes_R, nodes_C, adj_R, adj_C, in_deg_R, in_deg_C)
            if sorted_nodes is not None:
                cost = N + K
                if cost < best_cost:
                    best_cost = cost
                    best_seq = []
                    for ntype, nid in sorted_nodes:
                        if ntype == 'R':
                            V_r = v_col_str[id_to_row_indices[nid][0]]
                            for actual_r in id_to_row_indices[nid]:
                                best_seq.append(f"y={actual_r + 1} {V_r}")
                        else:
                            X_c = stroked_cids[nid]
                            for actual_c in id_to_col_indices[nid]:
                                best_seq.append(f"x={actual_c + 1} {X_c}")

    # ==========================================
    # CASE 2: All Columns are Stroked (Base = Row)
    # ==========================================
    for u_rid in range(U_R):
        u_row_str = id_to_row[u_rid]
        is_valid = True
        L = 0 
        stroked_rids = {}
        
        for rid in range(U_R):
            if rid == u_rid: continue
            row_str = id_to_row[rid]
            diffs = set()
            
            for char_r, char_u in zip(row_str, u_row_str):
                if char_r != char_u:
                    diffs.add(char_r)
                    if len(diffs) > 1: break
                    
            if len(diffs) > 1:
                is_valid = False
                break
            if len(diffs) == 1:
                Y_r = diffs.pop()
                stroked_rids[rid] = Y_r
                L += len(id_to_row_indices[rid])
                
        if is_valid:
            nodes_C = list(range(U_C))
            nodes_R = list(stroked_rids.keys())
            adj_C = {cid: [] for cid in nodes_C}
            adj_R = {rid: [] for rid in nodes_R}
            in_deg_C = {cid: 0 for cid in nodes_C}
            in_deg_R = {rid: 0 for rid in nodes_R}
            
            for cid in nodes_C:
                U_c = u_row_str[id_to_col_indices[cid][0]]
                for rid in nodes_R:
                    Y_r = stroked_rids[rid]
                    if U_c == Y_r: continue
                    actual_cell = id_to_row[rid][id_to_col_indices[cid][0]]
                    
                    if actual_cell == Y_r:
                        adj_C[cid].append(rid)
                        in_deg_R[rid] += 1
                    else:
                        adj_R[rid].append(cid)
                        in_deg_C[cid] += 1
                        
            sorted_nodes = get_topo_sort(nodes_R, nodes_C, adj_R, adj_C, in_deg_R, in_deg_C)
            if sorted_nodes is not None:
                cost = M + L
                if cost < best_cost:
                    best_cost = cost
                    best_seq = []
                    for ntype, nid in sorted_nodes:
                        if ntype == 'C':
                            U_c = u_row_str[id_to_col_indices[nid][0]]
                            for actual_c in id_to_col_indices[nid]:
                                best_seq.append(f"x={actual_c + 1} {U_c}")
                        else:
                            Y_r = stroked_rids[nid]
                            for actual_r in id_to_row_indices[nid]:
                                best_seq.append(f"y={actual_r + 1} {Y_r}")

    # ==========================================
    # Output Resolution
    # ==========================================
    if best_cost == float('inf'):
        print("impossible")
    else:
        print(best_cost)
        for instr in best_seq:
            print(instr)

if __name__ == '__main__':
    solve()
