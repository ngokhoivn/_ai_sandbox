import sys
import re

def main():
    if len(sys.argv) < 2:
        return
    with open(sys.argv[1], 'r') as f:
        lines = f.readlines()
        
    in_if = False
    for i, line in enumerate(lines):
        if re.search(r'\bif\s*\(', line):
            print(f"--- Line {i+1} ---")
            print("".join(lines[i:i+6]))

if __name__ == "__main__":
    main()
