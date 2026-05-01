import json
import os
import re

with open('samsara_matrix.json', 'r') as f:
    data = json.load(f)

key_to_cat = {}
for cat, items in data.items():
    if isinstance(items, dict):
        for key in items.keys():
            key_to_cat[key] = cat.lower()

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
        
    def replacer(match):
        key = match.group(1)
        if key in key_to_cat:
            correct_cat = key_to_cat[key]
            return f"zen::matrix::{correct_cat}::{key}"
        return match.group(0)

    new_content = re.sub(r'(?:zen::)?config::(?:[a-z_]+::)?([A-Za-z0-9_]+)', replacer, content)
    
    def replacer2(match):
        wrong_cat = match.group(1)
        key = match.group(2)
        if key in key_to_cat:
            correct_cat = key_to_cat[key]
            return f"zen::matrix::{correct_cat}::{key}"
        return match.group(0)
        
    new_content = re.sub(r'zen::matrix::([a-z_]+)::([A-Za-z0-9_]+)', replacer2, new_content)
    
    new_content = re.sub(r'zen::matrix::[a-z_]+::INDRIYA_COUNT', '10', new_content)
    new_content = re.sub(r'(?:zen::)?config::INDRIYA_COUNT', '10', new_content)
    
    if new_content != content:
        with open(file_path, 'w') as f:
            f.write(new_content)

print("Fixed config:: and zen::matrix:: everywhere!")
