import json

with open('samsara_matrix.json', 'r') as f:
    data = json.load(f)

data['PHYSIOLOGY'].update({
    "EMOTION_DELTA_COUNT": 35,
    "MANAS_STATES_COUNT": 4,
    "EMOTION_PAYLOAD_MAX": "0x22",
    "MATRIX_ACTS": 4,
    "MATRIX_INTENSITY": 2,
    "PLUTCHIK_DIMENSIONS": 8
})

data['TOPOLOGY'].update({
    "NUANCE_NEUTRAL": 0,
    "NUANCE_HIGH_AX0": 1,
    "NUANCE_LOW_AX0": 2,
    "NUANCE_CAKSU_DOM": 3,
    "NUANCE_SROTRA_DOM": 4,
})

with open('samsara_matrix.json', 'w') as f:
    json.dump(data, f, indent=4)

def replace_file(path, replacements):
    with open(path, 'r') as f:
        content = f.read()
    new_content = content
    for old, new in replacements:
        new_content = new_content.replace(old, new)
    if new_content != content:
        with open(path, 'w') as f:
            f.write(new_content)

replace_file('citta/chetana_dvara.hpp', [
    ('SENSE_EMO', 'zen::matrix::opcode::SENSE_EMO'),
    ('SENSE_MANAS', 'zen::matrix::opcode::SENSE_MANAS'),
    ('SENSE_CHAN', 'zen::matrix::opcode::SENSE_CHAN'),
    ('SENSE_NHIN', 'zen::matrix::opcode::SENSE_NHIN'),
    ('SENSE_NGHE', 'zen::matrix::opcode::SENSE_NGHE'),
    ('SENSE_GIAC', 'zen::matrix::opcode::SENSE_GIAC'),
    ('PL_CATEGORY', 'zen::matrix::opcode::PL_CATEGORY'),
    ('PL_SUB_TYPE', 'zen::matrix::opcode::PL_SUB_TYPE'),
    ('PL_SOURCE', 'zen::matrix::opcode::PL_SOURCE'),
    ('PL_DURATION', 'zen::matrix::opcode::PL_DURATION'),
    ('zen::matrix::opcode::zen::matrix::opcode::', 'zen::matrix::opcode::')
])
