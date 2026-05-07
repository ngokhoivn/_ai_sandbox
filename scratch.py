import json
import subprocess
import re

with open("samsara_matrix.json", "r") as f:
    data = json.load(f)

def extract_keys(d, prefix=""):
    keys = []
    for k, v in d.items():
        if isinstance(v, dict):
            keys.extend(extract_keys(v, k))
        else:
            keys.append(k)
    return keys

all_keys = extract_keys(data)
dead_keys = []

for key in all_keys:
    # Search for the key in C++/C/Python files, excluding generated files
    cmd = f"grep -rE '\\b{key}\\b' citta/ kaya/ maya/ bardo/ | grep -v 'rupa_mandala.hpp' | grep -v 'ssot_constants.h' | grep -v '.pyc'"
    try:
        res = subprocess.run(cmd, shell=True, capture_output=True, text=True)
        # Also check if it's used in samsara_matrix.json as a value (e.g. topology::DRAWER_COUNT)
        cmd2 = f"grep -E '\\b{key}\\b' samsara_matrix.json"
        res2 = subprocess.run(cmd2, shell=True, capture_output=True, text=True)
        # Filter out the definition itself
        used_in_json = len([l for l in res2.stdout.strip().split('\n') if key in l and f'"{key}":' not in l]) > 0
        
        if res.returncode != 0 and not used_in_json:
            dead_keys.append(key)
    except Exception as e:
        pass

print("DEAD_KEYS:", dead_keys)
