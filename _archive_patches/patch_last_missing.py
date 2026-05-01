import json

with open('samsara_matrix.json', 'r') as f:
    data = json.load(f)

data['OPCODE'].update({
    "GATEWAY_EMIT": "0x55",
    "TELEMETRY_TENSION": "0x56",
    "TELEMETRY_AXIOM": "0x57",
    "TELEMETRY_REBOUND": "0x58",
})

data['TOPOLOGY'].update({
    "PACKET_OFFSET_DRAWER": "topology::PACKET_OFFSET_AXIS + topology::AXIS_COUNT",
    "PACKET_OFFSET_NUANCE": "topology::PACKET_OFFSET_DRAWER + topology::DRAWER_COUNT"
})

data['PHYSIOLOGY'].update({
    "EMOTION_PEAK_THRESHOLD": 80,
    "EMOTION_MIN": 0,
    "EMOTION_MAX": 100
})

with open('samsara_matrix.json', 'w') as f:
    json.dump(data, f, indent=4)

