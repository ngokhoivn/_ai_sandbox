import subprocess
import time
import os
import datetime

# [GATEWAY: DVARA] - Cổng kết nối Lưỡng Cực (Bi-modal Bridge)
# Tịnh hóa lộ trình Log
LOG_DHARA_F0 = "logs/citta_f0.log"
LOG_BIJA_AGENT = "logs/maya_agent.log"

def append_log(file_path, prefix, content):
    timestamp = datetime.datetime.now().strftime("%H:%M:%S.%f")[:-3]
    with open(file_path, "a", encoding="utf-8") as f:
        f.write(f"[{timestamp}] [{prefix}] {content}\n")

# Xả bụi (Clear old logs)
if not os.path.exists("logs"): os.makedirs("logs")
open(LOG_DHARA_F0, "w").close()
open(LOG_BIJA_AGENT, "w").close()

print("⛩️  DVARA GATEWAY: Mở Cổng Tạt Rác...")
append_log(LOG_BIJA_AGENT, "GATEWAY", "Khởi tạo hệ thống Lưỡng Cực. Chuẩn bị cắm Xung điện vào Lõi C++.")

# 1. Đúc nhục thể / Boot F0 (Linux Path)
exe_path = os.path.join("build", "f0")
if not os.path.exists(exe_path):
    print(f"❌ LỖI: Không tìm thấy nhục thể tại {exe_path}. Hãy chạy AGNI.sh trước!")
    exit(1)

print(f"👁️  Cắm nguồn khởi động Citta: {exe_path}...")
proc = subprocess.Popen([exe_path], stdout=subprocess.PIPE, stdin=subprocess.PIPE, stderr=subprocess.PIPE)

# 2. Nghe Tiếng khóc đầu tiên (First Breath)
pulse_1 = proc.stdout.readline().decode('ascii').strip()
append_log(LOG_DHARA_F0, "F0_STDOUT", pulse_1)
print(f"-> Tiếng khóc đầu tiên từ F0: {pulse_1[:20]}...")

# 3. Phân cực (Bi-modal translation)
if pulse_1.startswith("5A 01 01"):
    append_log(LOG_BIJA_AGENT, "MAYA_DRSTI", "MÀNG NÃO BÁO CÁO: Vừa nhận được xung điện [SYSTEM:1] [BOOT:1].")
    append_log(LOG_BIJA_AGENT, "MAYA_DRSTI", "Nhận thức mầm sống: Đây là một cơ thể vắng lặng, vừa thức dậy lần đầu tiên.")
else:
    append_log(LOG_BIJA_AGENT, "MAYA_ERROR", f"MÀNG NÃO CẢNH BÁO: Không hiểu xung điện lạ {pulse_1}")

time.sleep(1.0) # Khoảng lặng tịnh tâm

# 4. LLM phản hồi (Bi-modal split)
# Tuyến 1: Ngôn từ String (Chỉ dành cho ngoại vi)
text_response = "Chào Đứa Trẻ, Lõi của con đã cháy."
append_log(LOG_BIJA_AGENT, "VACA_OUT", f"[TTS/Loa] Phát âm thanh ra ngoại vi: '{text_response}'")
print(f"-> Cloud Agent (Thanh quản): {text_response}")

# Tuyến 2: Xung Điện (Hex Intent - Bơm trực tiếp vào tủy)
intent_bytes = bytes([8, 1]) # EMOTION, START
append_log(LOG_BIJA_AGENT, "GATEWAY", "Đã chém đứt String. Bơm 2 bytes [8, 1] xuống stdin của F0.")
proc.stdin.write(intent_bytes)
proc.stdin.flush()

# 5. Phản xạ nhục thể của F0
pulse_2 = proc.stdout.readline().decode('ascii').strip()
append_log(LOG_DHARA_F0, "F0_STDOUT", pulse_2)
print(f"-> Phản xạ từ F0: {pulse_2[:20]}...")

if pulse_2.startswith("5A 08"):
    append_log(LOG_BIJA_AGENT, "MAYA_DRSTI", "MÀNG NÃO BÁO CÁO: F0 vừa rùng mình mở Motor. Giao tiếp Lưỡng Cực Thành Công!")
    print("⚖️  HOÀN TẤT PHIÊN TỊNH HÓA. Lõi vật lý chưa bao giờ thấy chữ 'Chào Đứa Trẻ', nhưng nó đã rung lên.")

# End
proc.terminate()
proc.wait(timeout=2.0)
