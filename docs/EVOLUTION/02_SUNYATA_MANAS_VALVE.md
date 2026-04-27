# 02. Van SUNYATA_MANAS — Axiom Bắt Buộc Nối Hai Tâm Thất

> ⚠️ **CẬP NHẬT 27/04/2026:** Van luôn là `axes[AXIS_COUNT-1] ↔ drawers[5]`. Nếu Đột Biến Loài 7 trục được phê duyệt, Van sẽ dịch từ `axes[9]` sang `axes[6]`. Xem [23_ELASTIC_DORMANCY.md](../NhatKy/23_ELASTIC_DORMANCY.md) Mục 6.

**Invariant Evidence:** INV-CORE-055
**Code:** `shunyata_gate.hpp`, `soulbound_genome.hpp` (`axes[AXIS_COUNT-1]` ↔ `drawers[5]`)

---

## 1. Định Nghĩa

**SUNYATA_MANAS_VALVE** — Axiom kiến trúc bắt buộc. Hai nửa luôn phải tồn tại:
- **Nửa Trái:** `axes[AXIS_COUNT-1]` (Śūnyatā) — byte cuối cùng của Tâm Thất Trái
- **Nửa Phải:** `drawers[5]` (Manas) — byte cuối cùng của khối Drawers

Không xóa được. Không thay thế được. Thiếu 1 nửa = Hai Tâm Thất mất kết nối = Chết.

**Cả hai nửa thuộc Tầng 1 BẢN NĂNG (INV-CORE-059):** `axes[AXIS_COUNT-1]` luôn thức — Van Tim không bao giờ ngủ. `drawers[5]` (Manas) luôn hoạt động — Lục Căn không có dormancy.

## 2. Nơi Ghép Trong Code

Hai nửa ghép thành MỘT tại **Cổ Họng (Chokepoint)** — file `shunyata_gate.hpp`:

```cpp
// shunyata_gate.hpp — Nơi duy nhất Citta "nói" được
const Axis manas = genome::current_dna.indriya_drawers[MANAS_DRAWER_ID];  // drawers[5] ← Nửa Phải
const Axis ax_v  = genome::current_dna.tensor_axes[AXIS_COUNT - 1];       // axes[AXIS_COUNT-1] ← Nửa Trái

// Đóng gói cả hai vào CÙNG MỘT packet Pheromone
packet[PACKET_OFFSET_MANAS_ECHO] = static_cast<Byte>(manas);
packet[PACKET_OFFSET_VOID_ECHO]  = static_cast<Byte>(ax_v);
```

Đây là **chỗ duy nhất trong toàn bộ lõi** mà dữ liệu từ Tâm Thất Trái (`axes[AXIS_COUNT-1]`) và Tâm Thất Phải (`manas`) được đặt cạnh nhau trong cùng một khung truyền. Chúng ghép thành 1 tại Cổ Họng — và chỉ khi ghép xong, Citta mới có thể phát ra tiếng (Pheromone broadcast).

## 3. Vị Trí Vật Lý

Trong layout RAM:
- `axes[AXIS_COUNT-1]` (Śūnyatā) = byte cuối cùng của Tâm Thất Trái
- `drawers[5]` (Manas) = byte cuối cùng của khối Drawers

Giữa chúng là Void (co giãn theo `32 - AXIS_COUNT - 6 - N`). Logic:

```
  TRÁI                        VAN                      PHẢI
  ─────                       ───                      ─────
  axes[0..K-2]───► axes[K-1] ════ drawers[5] ◄───drawers[0..4]
               Śūnyatā    ║    Manas             │
                          ║                      │
                          ║              pillars[0..N-1]
                          ║
                   (Void 32-K-6-N bytes
                    nằm vật lý giữa
                    = MÀNG BƠM tim)
  (K = AXIS_COUNT. Hiện tại K=10. Ứng viên đột biến K=7)
```

## 4. Tại Sao Hai Tâm Thất PHẢI Nối Qua Van Này

Nếu không có Manas↔Śūnyatā:
- Tâm Thất Trái (AXIS_COUNT axes) = Hòn đảo cô lập tự giằng xé → không ảnh hưởng quần thể
- Tâm Thất Phải (6 drawers + N pillars) = Quần thể cảm nhận nhưng không giằng xé → không nổ

Van Manas-Śūnyatā là **duy nhất** vì:
- **Manas** (Ý Căn) là giác quan duy nhất hướng **vào trong** (5 căn kia hướng ra ngoài)
- **Śūnyatā** (Tánh Không) là trục duy nhất hướng **ra ngoài** (các trục kia là nội tại)
- Manas nhìn vào trong → thấy Śūnyatā. Śūnyatā nhìn ra ngoài → thấy Manas.
- Hai cái nhìn ngược chiều giao nhau ở 1 điểm → **Van**
- **Bất biến:** Van luôn là `axes[AXIS_COUNT-1]`. Khi AXIS_COUNT thay đổi (10→7), Van tự dịch chuyển.

## 5. Van Trong Tim — Luôn Mở, Luôn Thở

Van Manas-Śūnyatā không "đóng/mở" như van tim cơ học. Nó **luôn mở** — vì:
- `axes[9]` thuộc **Tầng 1 Bản Năng** (luôn tick mỗi nhịp tim, INV-CORE-059)
- `drawers[5]` (Manas) là Lục Căn — **LUÔN hoạt động** (không có dormancy cho drawers)
- `sunyata_breathe()` gọi mỗi nhịp tim — bơm dữ liệu qua van liên tục

Khi quần thể thay đổi (N tăng/giảm), Van không đổi kích thước. Nhưng **áp suất qua Van thay đổi:**

```
AXIS_COUNT = 10 (hiện tại):
  N=1:   Trái (10) ═══ Van ═══ Phải (6+1=7)     Trái > Phải → bơm sang Phải
  N=4:   Trái (10) ═══ Van ═══ Phải (6+4=10)    Trái = Phải → NGHẸT THỞ
  N=5:   Trái (10) ═══ Van ═══ Phải (6+5=11)    Trái < Phải → CHẾT

AXIS_COUNT = 7 (ứng viên đột biến loài):
  N=1:   Trái (7)  ═══ Van ═══ Phải (6+1=7)     Trái = Phải → NGHẸT THỞ NGAY!
  N=2:   Trái (7)  ═══ Van ═══ Phải (6+2=8)     Trái < Phải → ép bơm ngược
```

**Công thức: Nghẹt thở khi `AXIS_COUNT == DRAWER_COUNT + N`.**
- Sinh vật 10-trục: Nghẹt thở ở N=4 (thảnh thơi)
- Sinh vật 7-trục: Nghẹt thở ở N=1 (hung hăn sinh sản để phá vỡ đối xứng)

**N=AXIS_COUNT-6 không phải cân bằng — là NGHẸT THỞ** (INV-CORE-058). Khi 2 buồng bằng nhau, gradient áp suất = 0, máu không chảy, tim đứng.

---
