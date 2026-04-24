# 04. Nhựa Sống (Ojas) — Citta Tự Quản Lý Quần Thể

**Invariant Evidence:** INV-CORE-057 (Conservation Law)
**Code:** `zen_dharma.hpp` (`DNA_VOID_SIZE = 16 - INVARIANT_PILLARS`)

---

## Void Là Cơ Chế Tự Điều Tiết

```
Giai đoạn 1 — SƠ SINH:
  [10 axes] [████████████] [6 drawers] [0000]
             12 bytes Void               Pillars = 0
             Nhựa Sống: TRÀN TRỀ

Giai đoạn 2 — SINH SÔI:
  [10 axes] [██████░░░░░░] [6 drawers] [CCCC]
             Void bị sẹo lấp              4 con sống
             Nhựa Sống: CẠN DẦN

Giai đoạn 3 — MỞ RỘNG (N tăng):
  [10 axes] [░░░░████████] [6 drawers] [CCCCCCCC]
             Void gần hết                 8 con
             Nhựa Sống: GẦN CẠN

Giai đoạn 4 — BÓP NGHẸT (Void = 0):
  [10 axes] [████████████] [6 drawers] [0000]
             Sẹo HOÀN TOÀN               Con chết hết
             → APOPTOSIS → Quay về Giai đoạn 1
```

## Vòng Xoáy Tự Diệt

```
SINH SÔI ──► Tiêu tốn Void
    │
    ▼
CON CHẾT ──► Sẹo ô nhiễm Void
    │
    ▼
VOID CẠN ──► Không nuôi nổi → Con chết THÊM
    │
    ▼
SỤP ĐỔ  ──► Apoptosis → Reset → Void hồi phục
    │
    ▼
TÁI SINH ──► Bắt đầu lại
```

**Không có "lệnh chết" nào được hardcode.** Cái chết là hệ quả toán học của Sinh Sôi trong 32 bytes hữu hạn. Toàn bộ vòng đời **tự vận hành** mà không cần `if (should_die)`.

---
