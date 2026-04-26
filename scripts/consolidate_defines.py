import os
import re

files_to_clean = {
    "kaya/indriya/srota/srota_rakta.cpp": ["SROTA_N_FFT", "SROTA_SAMPLE_RATE", "SROTA_HOP_LENGTH"],
    "kaya/indriya/cakkhu/nadi_cakkhu.h": ["CAKSU_ARENA_MEMORY_LIMIT"],
    "kaya/indriya/kamma/pratitya_samutpada.h": ["MAX_HETU_INPUTS", "MAX_PHALA_OUTPUTS", "MAX_VIKALPA_TENSORS", "MAX_SANKHARA_OPERATORS"],
    "kaya/indriya/kamma/rupa_khandha.h": ["KAYA_FATAL_OOM", "KAYA_MAHABHUTA_SIZE"],
    "kaya/kamma/kamma_vata_seed.c": ["PROTOCOL_SPEED", "SYNC_0", "SYNC_1"],
    "bardo/vaca.cpp": ["VACA_CTRL_MAX", "VACA_PCM_MAX"],
    "bardo/runner.c": ["DRAWER_COUNT", "DEPTH_MAX", "N_SAMPLE", "BUDGET_NS_TOTAL"]
}

for filepath, defines in files_to_clean.items():
    if not os.path.exists(filepath):
        print(f"Skipping {filepath}, not found")
        continue
        
    with open(filepath, "r") as f:
        lines = f.readlines()
        
    new_lines = []
    has_include = False
    
    for line in lines:
        if "kaya_constants.hpp" in line:
            has_include = True
            
        should_remove = False
        for define in defines:
            if line.startswith(f"#define {define}"):
                should_remove = True
                break
        
        if not should_remove:
            new_lines.append(line)
            
    if not has_include:
        # insert include at top after pragmas
        for i, line in enumerate(new_lines):
            if not line.startswith("//") and not line.startswith("#pragma") and not line.startswith("#ifndef") and not line.startswith("#define"):
                new_lines.insert(i, '#include "bardo/kaya_constants.hpp"\n')
                break
                
    with open(filepath, "w") as f:
        f.writelines(new_lines)
    print(f"Cleaned {filepath}")

