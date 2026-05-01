import json

with open('samsara_matrix.json', 'r') as f:
    data = json.load(f)

# Missing Physiology constants
data['PHYSIOLOGY'].update({
    "HEALING_BIRTH_THRESHOLD": "(1024 + physiology::ZENO_SCAR_FLOOR - 1) / physiology::ZENO_SCAR_FLOOR",
    "SIGNED_BYTE_PIVOT": "(topology::VOID_FILLED >> 1)",
    "SIGNED_BYTE_WRAP": "(topology::VOID_FILLED + 1)",
})

# Missing Topology constants
data['TOPOLOGY'].update({
    "DNA_VOID_SIZE": "32 - topology::AXIS_COUNT - topology::DRAWER_COUNT - topology::INVARIANT_PILLARS"
})

with open('samsara_matrix.json', 'w') as f:
    json.dump(data, f, indent=4)
