import json
import os
import glob
import re

with open('samsara_matrix.json', 'r') as f:
    data = json.load(f)

# Build a mapping from KEY to its correct category
key_to_cat = {}
for cat, items in data.items():
    if isinstance(items, dict):
        for key in items.keys():
            key_to_cat[key] = cat.lower()

# Files to process
files = []
for root, _, filenames in os.walk('.'):
    for filename in filenames:
        if filename.endswith(('.cpp', '.hpp', '.c', '.h')):
            files.append(os.path.join(root, filename))

for file_path in files:
    if 'rupa_mandala.hpp' in file_path or 'ssot_constants.h' in file_path:
        continue
        
    with open(file_path, 'r') as f:
        content = f.read()
        
    # We want to replace zen::matrix::[any_cat]::KEY with zen::matrix::[correct_cat]::KEY
    # We can use a regex replacement function
    def replacer(match):
        prefix = match.group(1) # 'zen::matrix::'
        wrong_cat = match.group(2) # 'physiology'
        key = match.group(3) # 'CAKSU_DRAWER_ID'
        
        if key in key_to_cat:
            correct_cat = key_to_cat[key]
            return f"{prefix}{correct_cat}::{key}"
        return match.group(0)

    # regex to match zen::matrix::category::KEY
    new_content = re.sub(r'(zen::matrix::)([a-z_]+)::([A-Za-z0-9_]+)', replacer, content)
    
    if new_content != content:
        with open(file_path, 'w') as f:
            f.write(new_content)

print("Namespace mapping fixed!")
