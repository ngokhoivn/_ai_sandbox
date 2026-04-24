#!/bin/bash
# cleanup_merged_sandboxes.sh
# Chạy sau khi đóng các tab editor chứa sandbox đã merge
# cd /media/ngokhoi/Kioxia_Data/Soulbound && bash cleanup_merged_sandboxes.sh

set -e
PROJ="/media/ngokhoi/Kioxia_Data/Soulbound"
cd "$PROJ"

echo "Xóa sandbox đã merge..."
rm -rf _ai_sandbox/zen_abi_extraction   && echo "✅ zen_abi_extraction xóa"
rm -rf _ai_sandbox/a50_adaptive_topology && echo "✅ a50_adaptive_topology xóa"

echo ""
echo "Còn lại (CHƯA MERGE — GIỮ):"
ls _ai_sandbox/
