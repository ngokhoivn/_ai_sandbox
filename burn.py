import json

with open('samsara_matrix.json', 'r') as f:
    data = json.load(f)

dead_keys = ['NUCLEUS', 'GHRANA', 'SENSE_PATTERN', 'PHEROMONE_HEARTBEAT', 'PHEROMONE_WARNING', 'PHEROMONE_REBOUND', 'SYSTEM_ACK', 'WARN_BUFFER_FULL', 'WARN_ORPHAN_HANDLER', 'PL_INTENSITY', 'VOID_EMPTY', 'VIKALPA_LABEL_OFFSET', 'TENSION_THRESHOLD_576', 'DRAWER_THRESHOLD_30', 'SCENT_PHASE_PANIC_MASK', 'SCENT_PHASE_SHIFT', 'T6_PENALTY', 'FERTILITY_SHIFT', 'SIN_SPEED_SHIFT', 'COST_DERIV_SHIFT', 'MAX_SEGMENTS_ARRAY', 'HEALING_BIRTH_THRESHOLD', 'SWARM_SCAVENGE_DIRS', 'NECRO_SHIFT_BASE', 'BOOT_STEP_SHIFT', 'OJAS_SCENT_SHIFT', 'CLAUSTROPHOBIA_SHIFT', 'SHADE_SHIFT', 'RAIN_SHIFT', 'RAIN_SPREAD_SHIFT', 'TREE_G_THRESHOLD', 'TREE_WATER_MIN', 'TREE_DECOMP_SHIFT', 'TREE_WATER_DRINK', 'TREE_ROOT_SHIFT', 'OCEAN_WATER_LEVEL', 'BRIGHTNESS_ATTENUATION_SHIFT', 'IDLE', 'CAM_READY', 'MIC_READY', 'HUD_READY', 'VACA_READY', 'KEY_READY', 'RDTSC_SHIFT_32', 'Q16_SHIFT', 'Q8_SHIFT', 'PROTOCOL_VERSION', 'WNOHANG']

# Special protection: SYNC keys might be used by JS or C but with SYNC_ prefix. Same for SYSTEM.
# Actually my python script in the last turn already proved they were dead because grep didn't find them even with prefixes.
# Let's delete them.

for section in data:
    for key in list(data[section].keys()):
        if key in dead_keys:
            del data[section][key]

with open('samsara_matrix.json', 'w') as f:
    json.dump(data, f, indent=2)

