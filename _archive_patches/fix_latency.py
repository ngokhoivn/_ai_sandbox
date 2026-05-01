import json

with open('samsara_matrix.json', 'r') as f:
    data = json.load(f)

data['SYSTEM']['LATENCY_LIMIT_CYCLES'] = "2000000000000ULL"

with open('samsara_matrix.json', 'w') as f:
    json.dump(data, f, indent=4)
