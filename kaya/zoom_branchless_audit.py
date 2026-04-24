import os
import sys

# Thêm đường dẫn gốc để gọi thư viện audit (nếu chạy từ trong thư mục kaya)
project_root = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))
sys.path.append(project_root)

from audit.gates.vaca.gate_vaca_sandbox import VacaA33GuillotineGate

def main():
    gate_a33 = VacaA33GuillotineGate()
    total_fatals = 0
    total_metrics = 0
    
    # Định dạng Markdown để dễ nhìn
    print("# KÍNH HIỂN VI SOI O(1) - KAYA/VACA\n")
    
    vaca_dir = os.path.join(os.path.dirname(__file__), "vaca")
    
    for root, _, files in os.walk(vaca_dir):
        for file in files:
            if file.endswith((".c", ".cpp", ".h", ".hpp")):
                file_path = os.path.join(root, file)
                # Tính đường dẫn tương đối để gọn gàng
                rel_path = os.path.relpath(file_path, project_root)
                
                with open(file_path, "r", encoding="utf-8") as f:
                    content = f.read()
                    content_lines = content.split('\n')
                    
                    violations = gate_a33.check_file(rel_path, content, content_lines)
                    fatals = [v for v in violations if v.severity == "FATAL"]
                    metrics = [v for v in violations if v.severity == "WARNING"]
                    
                    if violations:
                        print(f"## {rel_path} ({len(fatals)} Khối u FATAL | {len(metrics)} Cảnh báo METRIC)")
                        for v in violations:
                            line_idx = v.line_num - 1
                            code_snippet = content_lines[line_idx].strip() if line_idx < len(content_lines) else ""
                            # Lược bỏ các rule giống nhau, in ra lý do ngắn gọn
                            reason = v.message.split('!')[0] + ("!" if "!" in v.message else "")
                            if v.severity == "WARNING" and ":" in v.message:
                                reason = v.message.split(':')[0] + ":"
                            
                            flag = "❌ FATAL" if v.severity == "FATAL" else "⚠️ METRIC"
                            print(f"- **Dòng {v.line_num}** [{flag}]: `{code_snippet}`")
                            print(f"  > *{reason}*")
                        print()
                        total_fatals += len(fatals)
                        total_metrics += len(metrics)
                        
    print("---\n")
    print(f"**TỔNG CỘNG ĐIỂM CHẾT O(1) BỊ KHÓA (FATAL): {total_fatals}**")
    print(f"**TỔNG CỘNG VÒNG LẶP ĐANG THEO DÕI (METRIC): {total_metrics}**")

if __name__ == "__main__":
    main()
