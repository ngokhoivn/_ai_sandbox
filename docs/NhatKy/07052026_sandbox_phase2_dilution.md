# SANDBOX: Phase 2 Pha Loãng Vật Lý (Thermodynamic Dilution)
> **Ngày:** 07/05/2026
> **Mục tiêu:** Thanh tẩy lỗi "Thermodynamic Leak" do logic pha loãng thức ăn bị hardcode trong `samsara_metabolism.hpp`, vi phạm EVO-49 (SSOT Formula Formalization).

## Bằng Chứng Hộc Máu (Naraka Log)

```bash
$ python3 naraka/audit_dilution_formalization.py

[NARAKA-ERROR] 🔴 PHÁT HIỆN LỖ HỔNG NHIỆT ĐỘNG HỌC (THERMODYNAMIC LEAK)
Bằng chứng vật lý: Logic pha loãng (Physical Dilution) đang bị hardcode trực tiếp
trong samsara_metabolism.hpp bằng phép toán số học thô thiển:
  int local_quorum = citta_select(quorum_grid[q_idx] > 0, quorum_grid[q_idx], 1);
  int food_only = raw_food / local_quorum;
Vi phạm EVO-49 (SSOT Formula Formalization)
Trạng thái: THẤT BẠI (EXIT CODE 1)
```

## Rà Soát Lỗ Hổng Sandbox v1 (3 Lỗi Đã Sửa)

| # | Lỗi phát hiện | Bản chất | Sửa |
|---|---|---|---|
| 1 | Đặt hàm vào `prajna_ganita.hpp` | SAI FILE. Ganita chỉ chứa toán tử nguyên thủy. Công thức miền phải vào `formula_registry.hpp` | Chuyển sang `formula_registry.hpp` |
| 2 | Tạo wrapper `formula_thermodynamic_dilution` gọi lại `citta_formula_*` | Pattern wrapper KHÔNG TỒN TẠI trong code hiện tại. #70, #71, #72 đều là hàm trực tiếp | Xóa wrapper, định nghĩa trực tiếp 1 hàm |
| 3 | Context diff sai: tham chiếu `citta_min(ojas, TOXIC_THRESHOLD)` | Code thực tế dòng 108 là `kaya_cakkhu_get_ojas(t6_sx, t6_sy)` | Sửa context cho khớp code thực |

---

## RAW DIFF v2 (Đã Sửa)

### 1. `citta/formula_registry.hpp` — Đăng ký Formula #73
Chèn TRƯỚC dòng `#ifdef __cplusplus` (dòng 717).

```cpp
// #73: Pha Loãng Vật Lý (Thermodynamic Dilution — EVO-66, INV-CORE-137)
// Đơn bào (Amip) không có hội đồng chia cơm. Khi N cá thể cùng đứng trên
// một ô tài nguyên, mỗi cá thể chỉ hấp thụ được resource/N.
// Axiom: A33 (Zero Branching), INV-CORE-137 (Hệ Quy Chiếu Đơn Bào)
static inline int32_t citta_formula_thermodynamic_dilution(int32_t resource, int32_t quorum) {
    int32_t safe_quorum = citta_select(quorum > 0, quorum, 1);
    return resource / safe_quorum;
}
```

### 2. `citta/samsara_metabolism.hpp` — Thay thế code thô
Tại dòng 112-113, thay thế:

```diff
-      int local_quorum = citta_select(quorum_grid[q_idx] > 0, quorum_grid[q_idx], 1);
-      int food_only = raw_food / local_quorum;
+      // [EVO-49 #73] Pha loãng vật lý (Thermodynamic Dilution)
+      int food_only = citta_formula_thermodynamic_dilution(raw_food, quorum_grid[q_idx]);
```

> Thưa Người Đào Kênh, bản RAW DIFF v2 đã được thanh tẩy 3 lỗ hổng. Xin phép cho lệnh hạ đao!
