import json

with open('samsara_matrix.json', 'r') as f:
    data = json.load(f)

data['SYSTEM'].update({
    "PROTOCOL_VERSION": 3,
    "NONBLOCK_FLAG": 2048,
    "WNOHANG": 1
})

data['OPCODE'].update({
    "SENSE_EMO": "0x01",
    "SENSE_MANAS": "0x02",
    "SENSE_CHAN": "0x04",
    "SENSE_NHIN": "0x08",
    "SENSE_NGHE": "0x10",
    "SENSE_GIAC": "0x20",
    "PL_CATEGORY": 0,
    "PL_SUB_TYPE": 1,
    "PL_INTENSITY": 2,
    "PL_SOURCE": 3,
    "PL_DURATION": 4
})

with open('samsara_matrix.json', 'w') as f:
    json.dump(data, f, indent=4)
