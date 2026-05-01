import json

with open('samsara_matrix.json', 'r') as f:
    data = json.load(f)

data['PHYSIOLOGY']['EMOTION_MAX'] = "topology::VIKALPA_TENSION_BOUNDARY"

with open('samsara_matrix.json', 'w') as f:
    json.dump(data, f, indent=4)
