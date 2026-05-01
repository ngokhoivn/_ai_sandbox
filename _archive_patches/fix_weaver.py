import json

with open('samsara_matrix.json', 'r') as f:
    data = json.load(f)

# Move SWARM_SCAVENGE_DIRS to PHYSIOLOGY
val = data['TOPOLOGY'].pop('SWARM_SCAVENGE_DIRS')
data['PHYSIOLOGY']['SWARM_SCAVENGE_DIRS'] = val

with open('samsara_matrix.json', 'w') as f:
    json.dump(data, f, indent=4)

with open('bardo/mandala_weaver.py', 'r') as f:
    content = f.read()

# Replace `inline constexpr int {key} = {cpp_expr};` with auto
content = content.replace('inline constexpr int {key} = {cpp_expr};', 'inline constexpr auto {key} = {cpp_expr};')

with open('bardo/mandala_weaver.py', 'w') as f:
    f.write(content)
