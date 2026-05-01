import json
import re

with open('samsara_matrix.json', 'r') as f:
    data = json.load(f)

data['TOPOLOGY']['MAX_ROUTES'] = 16
data['TOPOLOGY']['EEPROM_KARMA_SIZE'] = "topology::PHEROMONE_SIZE"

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

replace_file('citta/samsara_boot.hpp', [
    ('config::indriya', 'zen::matrix::domain'),
    ('zen::NONBLOCK_FLAG', 'zen::matrix::system::NONBLOCK_FLAG')
])

replace_file('citta/samsara_io.hpp', [
    ('PL_SUB_TYPE', 'zen::matrix::opcode::PL_SUB_TYPE'),
    ('zen::matrix::opcode::zen::matrix::opcode::', 'zen::matrix::opcode::'),
    ('OPCODE_SCREAM_DEATH', 'SCREAM_DEATH'),
    ('OPCODE_SCREAM_SYNC', 'SCREAM_SYNC')
])

replace_file('citta/samsara_apoptosis.hpp', [
    ('OPCODE_SCREAM_DEATH', 'SCREAM_DEATH'),
    ('OPCODE_SCREAM_SYNC', 'SCREAM_SYNC')
])
