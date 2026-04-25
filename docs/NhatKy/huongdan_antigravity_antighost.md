Bước 1: Đóng hoàn toàn Antigravity
bash

pkill -9 antigravity

Bước 2: Xóa toàn bộ dữ liệu conversation và cache
bash

# Xóa toàn bộ conversation logs (đây là lý do bạn vẫn thấy lịch sử cũ)
rm -rf ~/.gemini/antigravity/conversations
rm -rf ~/.gemini/antigravity/brain
rm -rf ~/.gemini/antigravity/index*

# Xóa cache và session storage
rm -rf ~/.config/Antigravity
rm -rf ~/.cache/Antigravity

# Xóa thêm các file temp và lock
rm -rf /tmp/antigravity*
rm -rf /tmp/.com.google.Antigravity*