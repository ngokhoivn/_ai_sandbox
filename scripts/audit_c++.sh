#!/bin/bash

# Kịch bản Audit C++ (Dò tìm Gãy Đổ Xương Cốt)

VACA_DIR="khandha/vaca"

INCLUDES="-I${VACA_DIR} \
          -I${VACA_DIR}/prajna \
          -I${VACA_DIR}/pratitya \
          -I${VACA_DIR}/upaya \
          -I${VACA_DIR}/alaya"

echo "--------------------------------------------------------"
echo "🚑 CẤP CỨU C++: AUDIT THI THỂ VACA"
echo "--------------------------------------------------------"

# Tìm tất cả file .cpp để test compile
for file in $(find ${VACA_DIR} -name "*.cpp" -o -name "*.c"); do
    echo "Phẫu thuật: $file"
    g++ -std=c++17 -c "$file" $INCLUDES -o /dev/null 2>> audit_cxx.log
done

echo ""
echo "💀 CÁC VẾT CHÉM CHÍ TỬ (Báo Cáo Tủy Xương):"
if [ -f audit_cxx.log ]; then
    grep -E "error:|fatal error:" audit_cxx.log | head -n 30
    echo "..."
    echo "Tổng số lỗi: $(grep -c "error:" audit_cxx.log)"
    rm audit_cxx.log
else
    echo "Không tìm thấy file audit_cxx.log. Có thể không có compiler error nào được ghi lại."
fi
