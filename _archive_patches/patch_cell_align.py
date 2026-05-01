import json

with open('samsara_matrix.json', 'r') as f:
    data = json.load(f)

val = data['TOPOLOGY'].pop('DNA_SIZE')
data['TOPOLOGY']['CELL_ALIGNMENT_SIZE'] = val

with open('samsara_matrix.json', 'w') as f:
    json.dump(data, f, indent=4)
