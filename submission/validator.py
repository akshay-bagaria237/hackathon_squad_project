import sys

def validate(input_file, output_file):
    try:
        with open(input_file, 'r') as f:
            lines = f.readlines()
            if not lines: return False, "Empty input"
            N, M = map(int, lines[0].split())
            skills = list(map(int, lines[1].split()))
            conflicts = []
            for i in range(2, 2 + M):
                conflicts.append(tuple(map(int, lines[i].split())))
        
        with open(output_file, 'r') as f:
            lines = f.readlines()
            if len(lines) < 2: return False, "Output must have 2 lines"
            reported_sum = int(lines[0].strip())
            selected = list(map(int, lines[1].split()))
        
        # Check skill sum
        actual_sum = 0
        for idx in selected:
            if idx < 1 or idx > N:
                return False, f"Index {idx} out of range [1, {N}]"
            actual_sum += skills[idx-1]
        
        if actual_sum != reported_sum:
            return False, f"Sum mismatch: Reported {reported_sum}, Actual {actual_sum}"
        
        # Check independence
        selected_set = set(selected)
        if len(selected_set) != len(selected):
            return False, "Duplicate indices in output"
            
        # Build adjacency for selected nodes only to save memory
        adj = {node: [] for node in selected_set}
        for u, v in conflicts:
            if u in selected_set and v in selected_set:
                return False, f"Conflict found: {u} and {v} are both selected"
        
        return True, f"Valid! Sum: {reported_sum}, Size: {len(selected)}"

    except Exception as e:
        return False, f"Validation Error: {str(e)}"

if __name__ == "__main__":
    if len(sys.argv) < 3:
        print("Usage: python validator.py <input> <output>")
        sys.exit(1)
    
    success, msg = validate(sys.argv[1], sys.argv[2])
    print(msg)
    if not success:
        sys.exit(1)
