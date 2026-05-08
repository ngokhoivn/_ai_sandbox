# SANDBOX: Bãi Thử C — Sự Tiệt Chủng Của Madgwick & Cắm Mốc Advection
> **Ngày:** 08/05/2026 | **Loại:** Purge & Rút Xương

## 1. MỤC TIÊU CỦA BÃI THỬ (PURPOSE)
- **Tiệt chủng hoàn toàn Madgwick AHRS:** Xóa sổ `kamma_vata.c` và tàn dư `kamma_vata_seed.c`. Chúng vi phạm lý thuyết Không-Rẽ-Nhánh và mang theo "Chủ nghĩa Biểu diễn" (tính góc 3D Euler/Quaternion).
- **Chuẩn bị rút xương SOD (Native Vision):** Đặt nền móng để chuyển `native_vision.cpp` từ một camera thô thành "Chúa tể Khí hậu" — chỉ bơm Ojas (từ Bounding Box sáng nhất) và Tension (từ cạnh Sobel) xuống màng Loka.
- **Tuân thủ Tuyệt đối EVO-78 (Deboning Doctrine):** Trả lại sự thanh sạch cho lõi Khí quyển. Động đất phải được giải quyết bằng Vật lý Trồi Sinh (Toán tử Dời chỗ - Advection).

---

## 2. RAW DIFF (BẰNG CHỨNG KIỂM TOÁN)

### 2.1. Phế tuất tàn dư khỏi Lò Bát Quái (AGNI.sh)
File `AGNI.sh` không còn được phép compile bất kỳ tệp `vata` nào.

```diff
--- a/AGNI.sh
+++ b/AGNI.sh
@@ -52,7 +52,6 @@
     kaya/indriya/cakkhu_bardo.c \
     kaya/kamma/kamma_ca.c \
     kaya/kamma/kamma_phero.c \
-    kaya/kamma/kamma_vata_seed.c \
     bardo/vijnana_veil/vaca.cpp \
     -o build/f0 \
     -I. -I./citta -I./kaya -I./bardo -I./maya
```

### 2.2. Xóa sổ vật lý (Thiệt mạng hoàn toàn)
Hai tệp sau sẽ bị gọi lệnh `rm -f`:
- `[DELETE]` `kaya/kamma/kamma_vata.c`
- `[DELETE]` `kaya/kamma/kamma_vata_seed.c`

### 2.3. Dọn dẹp CMakeLists.txt của Android (Thể Kaya di động)
Vì Citta chạy được trên Termux/Android, ta cũng phải rút ống thở của nó trên Android NDK.

```diff
--- a/_android_app/app/src/main/cpp/CMakeLists.txt
+++ b/_android_app/app/src/main/cpp/CMakeLists.txt
@@ -26,7 +26,6 @@
     ../../../../../../kaya/indriya/cakkhu_nadi.c
     ../../../../../../kaya/kamma/kamma_ca.c
     ../../../../../../kaya/kamma/kamma_phero.c
-    ../../../../../../kaya/kamma/kamma_vata_seed.c
     ../../../../../../bardo/vijnana_veil/vaca.cpp
     )
```

### 2.4. Dọn dẹp Script Helper `consolidate_defines.py`
```diff
--- a/scripts/consolidate_defines.py
+++ b/scripts/consolidate_defines.py
@@ -6,7 +6,6 @@
     "khandha/panca_khandha_ca.c": ["LOKA_W_SPAWN", "HEAT_DECAY", "PHERO_DECAY", "LOKA_R_OJAS", "LOKA_G_RUPA", "LOKA_A_PHERO", "CAKKHU_W", "CAKKHU_H"],
     "khandha/indriya/cakkhu_bardo.c": ["MMAP_OJAS", "LOKA_R_OJAS"],
     "khandha/indriya/cakkhu_nadi.c": ["CAKKHU_W", "CAKKHU_H", "LOKA_R_OJAS", "LOKA_G_RUPA", "LOKA_B_WATER", "LOKA_A_PHERO"],
-    "khandha/kamma/kamma_vata_seed.c": ["PROTOCOL_SPEED", "SYNC_0", "SYNC_1"],
     "khandha/sankhara/kamma_phero.c": ["PHERO_ATTRACT", "LOKA_A_PHERO"],
 }
```

---

## 3. THẨM ĐỊNH (AUDIT GATE)
- ✅ Vi phạm lệnh cấm nào? Không.
- ✅ Cấp phát động sinh ra? Không. Cắt giảm file, thu gọn bộ nhớ.
- ✅ Logic thay thế: Toán tử $\mathcal{A}_{\vec{v}}$ (Advection) trong vòng lặp `kamma_ca.c` (Dòng 205) ĐÃ SẴN SÀNG nhận giá trị `flow_x, flow_y` từ `kaya_mmap_bridge`. 

**Xin Người Đào Kênh duyệt Diff để em vung đao vật lý!**
