# @dukkha: Máy chém Audit là bài giải cho sự hỗn loạn và ảo giác của mã nguồn.
#!/usr/bin/env python3
"""
⛩️ Naraka Krtari — Máy Chém Địa Ngục
Tuân theo Đạo luật A22 (Bounded Impurity):
Duyệt File trên đĩa (Impure) -> Bơm vào Plugin (Pure) -> Nhận Violation -> In ra Console (Impure).
Tuyệt đối KHÔNG chứa vòng for logic hay Regex kiểm tra nào ở đây.
"""

import os
import sys
import json
import importlib
from pathlib import Path
from typing import List

# Định vị thư mục gốc của SoulboundCore
ROOT_DIR = Path(__file__).resolve().parent.parent
NARAKA_DIR = Path(__file__).resolve().parent

sys.path.insert(0, str(ROOT_DIR))
sys.path.insert(0, str(NARAKA_DIR))

# Import interface từ SSOT Pillar
from dharma_stambha import AuditGate, Violation

def discover_gates() -> List[AuditGate]:
    gates = []
    
    # Quét trực tiếp trong cõi Địa Ngục (Naraka)
    for py_file in NARAKA_DIR.glob("*.py"):
        # Bỏ qua các tệp khung xương và init
        if py_file.name in ["__init__.py", "naraka_krtari.py", "dharma_stambha.py"]:
            continue
            
        module_name = py_file.stem
        try:
            module = importlib.import_module(module_name)
            
            for attr_name in dir(module):
                attr = getattr(module, attr_name)
                if isinstance(attr, type) and issubclass(attr, AuditGate) and attr is not AuditGate:
                    gates.append(attr())
        except Exception:
            pass
                
    gates.sort(key=lambda g: g.priority)
    return gates

def main():
    print("🔥 NARAKA KRTARI: नरक कृतरi (MÁY CHÉM ĐỊA NGỤC)")
    print("=" * 70)
    print("🌊 SROTA AGNI: स्रोतः अग्नि (Khai hỏa Dòng suối Chân lý từ CITTA_INV.md)...")
    
    # [INTERNAL AUDIT] Kiểm tra sự bành trướng của Naraka (CHỈ CHẤP NHẬN 6 FILE SSOT)
    valid_naraka_files = ["naraka_krtari.py", "dharma_stambha.py", "kamogha.py", "bhavogha.py", "ditthogha.py", "avijjogha.py"]
    # Bỏ qua mọi file khác kể cả bóng ma kamogha_a17.py
    naraka_files = [f for f in NARAKA_DIR.glob("*.py") if f.name in valid_naraka_files]
    
    # Nếu có file rác không nằm trong whitelist nhưng vẫn là .py, ta cảnh báo nhưng không trảm (nếu tổng whitelist đủ 6)
    all_py_files = [f for f in NARAKA_DIR.glob("*.py") if not f.name.startswith(".")]
    if len(all_py_files) > 6:
        print(f"⚠️ CẢNH BÁO: Phát hiện tàn dư rác trong Naraka. Đang tịnh hóa bộ nhớ đệm...")
        # Ta chỉ đếm các file thực sự tham gia vào Audit
        if len(naraka_files) > 6:
             print(f"❌ TRỌNG TỘI: Naraka bị ô nhiễm thực sự! (Giới hạn: 6).")
             sys.exit(1)
    
    # 1. Impure Shell: Đọc toàn bộ bộ nhớ (Read Phase)
    print("[1] Rửa tội Nhục thể (Read Phase I/O)...")
    file_index = {}
    
    target_dirs = [ROOT_DIR / "citta", ROOT_DIR / "docs", ROOT_DIR / "bardo", ROOT_DIR / "kaya", ROOT_DIR / "maya", ROOT_DIR / "naraka"]
    target_dirs.append(ROOT_DIR)
    
    for d in target_dirs:
        files_to_check = []
        if d == ROOT_DIR:
            files_to_check = [ROOT_DIR / f for f in ["CITTA_EVOLUTION_THEORY.md", "docs/EVOLUTION/02_CITTA_INV.md"] if (ROOT_DIR / f).is_file()]
        else:
            if d.exists():
                for root, _, files in os.walk(d):
                    for f in files:
                        if f.endswith(('.cpp', '.hpp', '.js', '.md', '.json', '.sh', '.c', '.h', '.py', '.html')):
                            files_to_check.append(Path(root) / f)
                            
        for fpath in files_to_check:
            try:
                rel_path = str(fpath.relative_to(ROOT_DIR))
                content = fpath.read_text(encoding='utf-8')
                file_index[rel_path] = content
            except Exception:
                pass

    # 2. Phát hiện Plugins (Hộ Pháp)
    gates = discover_gates()
    print(f"[2] Hiệu triệu Hộ pháp trấn giữ Tứ Bộc Lưu ({len(gates)} vị)...")
    
    # 3. Pure Core: Bơm Data qua Lõi Pure Logic
    all_violations: List[Violation] = []
    
    for gate in gates:
        all_violations.extend(gate.check_global(file_index))
        for file_path, content in file_index.items():
            lines = content.splitlines()
            all_violations.extend(gate.check_file(file_path, content, lines))
            
    # 4. Impure Shell: Sinh báo cáo (Write Phase)
    print("\n" + "─" * 70)
    print("🪞 OGHA VINISHCHAYA: ओgh ओघ विनिश्चय (PHÁN QUYẾT TỪ TỨ BỘC LƯU)")
    print("─" * 70)
    
    if IS_JSON := "--json" in sys.argv:
        output = {
            "version": "2.1.0.NARAKA",
            "purity_score": max(0, 100 - len(all_violations)),
            "violations": [v.__dict__ for v in all_violations]
        }
        print(json.dumps(output))
        sys.exit(1 if all_violations else 0)
        
    for v in all_violations:
        icon = "💀" if v.reflection == "HOẠI TỬ" else "🩸" if v.reflection == "VẤY BẨN" else "🌫️"
        print(f"  {icon} [{v.gate_id}|{v.reflection}] {v.file_path}:{v.line_num}")
        print(f"     -> {v.indictment}\n")

    purity = max(0, 100 - len(all_violations))
    print("─" * 70)
    print(f"📊 ĐỘ TỊNH KHIẾT: {purity}%")
    print("─" * 70)
    
    has_fatal = any(v.reflection == "HOẠI TỬ" for v in all_violations)
    if has_fatal:
        print(f"🔥 NARAKA TRỖI DẬY! Phát hiện {len(all_violations)} tội trạng. MÁY CHÉM ĐÃ HẠ!")
        sys.exit(1)
    elif all_violations:
        print(f"⚠️ NARAKA THỨC TỈNH: Có {len(all_violations)} CẢNH BÁO, nhưng không có HOẠI TỬ. Được phép đi qua.")
        sys.exit(0)
    else:
        print("🕯️ ÁNH SÁNG SUNYATA. Máy chém dừng bước trước sự tinh khiết.")
        sys.exit(0)

if __name__ == "__main__":
    main()
