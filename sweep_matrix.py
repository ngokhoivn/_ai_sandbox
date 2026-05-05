import json

with open("samsara_matrix.json", "r") as f:
    data = json.load(f)

fake_keys = [
    "TENSION_AGING_SHIFT",
    "OJAS_YOUTH_SHIFT",
    "RESERVE_ATROPHY_SHIFT",
    "SCAR_CRIPPLE_SHIFT",
    "VELOCITY_WIND_SHIFT",
    "SENILITY_DRAG_SHIFT",
    "OLD_AGE_SCENT_SHIFT",
    "ACID_BURN_SHIFT"
]

for section in data.values():
    if isinstance(section, dict):
        for key in fake_keys:
            if key in section:
                del section[key]

with open("samsara_matrix.json", "w") as f:
    json.dump(data, f, indent=4)

