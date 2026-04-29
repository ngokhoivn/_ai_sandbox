# SANDBOX G7 — Maya Landmark Bridge (Python → SHM)
> **Ngày:** 30/04/2026 | **Trạng thái:** ✅ ĐÃ MERGE (03:08)
> **Axiom:** Anti-Semantic Gate (GEMINI.md R.1), A34 (Locality)
> **Cross-ref:** G1 (Segmentation), G8 (Kaya Hook), `30042026_G1_G7_G8_cross_validation.md`

---

## 1. Thiết kế

MediaPipe 468 landmarks → Gộp thành **7 cụm giác quan** → Ghi centroid (x,y) vào SHM.

SHM format: `/dev/shm/queen_spawn.bin`
```
[N:u8][x0:u16][y0:u16][x1:u16][y1:u16]...[xN-1:u16][yN-1:u16]
Max: 1 + 7*4 = 29 bytes
```

7 nhóm: eye_L, eye_R, nose, mouth, forehead, chin, ear.

## 2. RAW DIFF — `bardo/camera_gateway.py`

Xem `30042026_G1_G7_G8_cross_validation.md` §II cho RAW DIFF đầy đủ.

## 3. Đánh giá

- ✅ Anti-Semantic: SHM chỉ chứa (x,y), không chứa tên nhãn
- ✅ Fallback: `except ImportError: pass` → G8 dùng Avalanche Hash
- ✅ Race condition: C đọc SHM 1 lần tại boot, Python ghi runtime → Không race
- 🟡 Hiệu năng: MediaPipe ~30ms/frame → Có thể chậm. Chạy async?
