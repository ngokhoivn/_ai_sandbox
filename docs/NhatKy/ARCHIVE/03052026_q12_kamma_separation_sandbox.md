# [SANDBOX] 03/05/2026 Q12: Phân Tách Indriya và Kamma (EVO-48)

## 1. Bằng chứng Vật lý từ Máy Chém (Audit First)

Tôi đã thiết lập Lưỡi Hái **INV-INDRIYA-003** để nghiêm cấm Mắt (Cakkhu) chứa các hàm Cơ Bắp (Kamma) như tiết mùi hay bốc hơi.
Khi chạy `./AGNI.sh`, hệ thống lập tức **hộc máu** (Exit Code 1) với 6 Tội trạng:

```text
  💀 [INV-INDRIYA-003|HOẠI TỬ] kaya/indriya/cakkhu_stub.c:334
     -> Mắt (Cakkhu) cấm chứa các thao tác Cơ Bắp (Kamma) tiết mùi/hủy diệt/khuếch tán (set_scent, set_courtship, ca_step, decay_). Hãy dời về kaya/kamma/.
  💀 [INV-INDRIYA-003|HOẠI TỬ] kaya/indriya/cakkhu_stub.c:426
  💀 [INV-INDRIYA-003|HOẠI TỬ] kaya/indriya/cakkhu_stub.c:438
  💀 [INV-INDRIYA-003|HOẠI TỬ] kaya/indriya/cakkhu_stub.c:440
  💀 [INV-INDRIYA-003|HOẠI TỬ] kaya/indriya/cakkhu_stub.c:441
  💀 [INV-INDRIYA-003|HOẠI TỬ] kaya/indriya/cakkhu_stub.c:442
🔥 NARAKA TRỖI DẬY! Phát hiện 6 tội trạng. MÁY CHÉM ĐÃ HẠ!
❌ PHÁN QUYẾT TỬ HÌNH! Máy chém Naraka đã hạ. Ngừng đúc nhục thể.
```

## 2. Kế hoạch Phẫu thuật (RAW DIFF)

Theo đúng thiết kế kiến trúc, ta sẽ tiến hành xé `kaya/indriya/cakkhu_stub.c` và dời đô sang `kaya/kamma/`. Tôi sẽ CẬP NHẬT (đổi tên) toàn bộ các hàm gọi thành `kaya_kamma_...` như bạn yêu cầu.

### DIFF 1: Xé nhỏ `kaya/indriya/cakkhu_stub.c`
Tạo các tệp mới để chứa logic phân tán:
- **`kaya/indriya/cakkhu_ojas.c`**:
  ```c
  // Chứa:
  static int read_effective_ojas(int x, int y, int salt);
  int kaya_cakkhu_get_ojas(unsigned short cx, unsigned short cy);
  ```

- **`kaya/indriya/ghana_phero.c`**:
  ```c
  // Chứa:
  static int read_effective_phero(int x, int y, int salt);
  int kaya_cakkhu_get_phero(unsigned short cx, unsigned short cy);
  int kaya_cakkhu_get_scent(unsigned short cx, unsigned short cy); // Đọc
  int kaya_cakkhu_get_courtship(unsigned short cx, unsigned short cy); // Đọc
  ```

### DIFF 2: Dời Cơ Bắp sang `kaya/kamma/`
- **`kaya/kamma/kamma_phero.c`**:
  ```c
  void kaya_kamma_set_scent(int cell_idx, unsigned char val) { /* ... */ }
  void kaya_kamma_set_courtship(int cell_idx, unsigned char val) { /* ... */ }
  void kaya_kamma_set_grazing(int cell_idx, unsigned char val) { /* ... */ }
  ```

- **`kaya/kamma/kamma_ca.c`**:
  ```c
  void kaya_kamma_ca_step() { /* ... citta_membrane_ca_step cũ ... */ }
  void kaya_kamma_decay_scent(int decay_rate) { /* ... */ }
  void kaya_kamma_decay_courtship(int decay_rate) { /* ... */ }
  ```

### DIFF 3: Cập nhật Lõi Citta (`citta/samsara_boot.hpp` và các tệp `#include`)
Thay đổi các khai báo liên kết ngoại vi:
```diff
- extern "C" void kaya_cakkhu_set_scent(int cell_idx, unsigned char val);
+ extern "C" void kaya_kamma_set_scent(int cell_idx, unsigned char val);

- extern "C" void kaya_cakkhu_decay_scent(int decay_rate);
+ extern "C" void kaya_kamma_decay_scent(int decay_rate);

- extern "C" void kaya_cakkhu_set_courtship(int cell_idx, unsigned char val);
+ extern "C" void kaya_kamma_set_courtship(int cell_idx, unsigned char val);

- extern "C" void kaya_cakkhu_decay_courtship(int decay_rate);
+ extern "C" void kaya_kamma_decay_courtship(int decay_rate);

- extern "C" void citta_membrane_ca_step(void);
+ extern "C" void kaya_kamma_ca_step(void);
```

### DIFF 4: Sửa CMake/Makefiles (`AGNI.sh` hoặc `build_kaya.sh`)
Bổ sung các tệp mới vào lệnh biên dịch:
```diff
  kaya/indriya/cakkhu_stub.c \
+ kaya/indriya/cakkhu_ojas.c \
+ kaya/indriya/ghana_phero.c \
+ kaya/kamma/kamma_phero.c \
+ kaya/kamma/kamma_ca.c \
```

---

> Chờ lệnh "Merge/Tiến hành" từ Người Đào Kênh để tôi sử dụng dao mổ cắt Diff vào vật lý!
