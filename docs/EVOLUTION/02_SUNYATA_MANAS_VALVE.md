# 02. Van SUNYATA_MANAS — Axiom Bắt Buộc Nối Hai Tâm Thất

**Invariant Evidence:** INV-CORE-055
**Code:** `shunyata_gate.hpp`, `soulbound_genome.hpp` (`axes[9]` ↔ `drawers[5]`)

---

## 1. Định Nghĩa

**SUNYATA_MANAS_VALVE** — Axiom kiến trúc bắt buộc. Hai nửa luôn phải tồn tại:
- **Nửa Trái:** `axes[9]` (Śūnyatā) — byte cuối cùng của Tâm Thất Trái
- **Nửa Phải:** `drawers[5]` (Manas) — byte cuối cùng của khối Drawers

Không xóa được. Không thay thế được. Thiếu 1 nửa = Hai Tâm Thất mất kết nối = Chết.

**Cả hai nửa thuộc Tầng 1 BẢN NĂNG (INV-CORE-059):** `axes[9]` luôn thức — Van Tim không bao giờ ngủ. `drawers[5]` (Manas) luôn hoạt động — Lục Căn không có dormancy.

## 2. Nơi Ghép Trong Code

Hai nửa ghép thành MỘT tại **Cổ Họng (Chokepoint)** — file `shunyata_gate.hpp`:

```cpp
// shunyata_gate.hpp — Nơi duy nhất Citta "nói" được
const Axis manas = genome::current_dna.indriya_drawers[MANAS_DRAWER_ID];  // drawers[5] ← Nửa Phải
const Axis ax9   = genome::current_dna.tensor_axes[AXIS_ID_9];             // axes[9]    ← Nửa Trái

// Đóng gói cả hai vào CÙNG MỘT packet Pheromone
packet[PACKET_OFFSET_MANAS_ECHO] = static_cast<Byte>(manas);
packet[PACKET_OFFSET_VOID_ECHO]  = static_cast<Byte>(ax9);
```

Đây là **chỗ duy nhất trong toàn bộ lõi** mà dữ liệu từ Tâm Thất Trái (`ax9`) và Tâm Thất Phải (`manas`) được đặt cạnh nhau trong cùng một khung truyền. Chúng ghép thành 1 tại Cổ Họng — và chỉ khi ghép xong, Citta mới có thể phát ra tiếng (Pheromone broadcast).

## 3. Vị Trí Vật Lý

Trong layout RAM:
- `axes[9]` (Śūnyatā) = **byte 9** = byte cuối cùng của Tâm Thất Trái
- `drawers[5]` (Manas) = **byte 27** = byte cuối cùng của khối Drawers

Giữa chúng là Void (16-N bytes, hiện tại 12). Logic:

```
  TRÁI                    VAN                      PHẢI
  ─────                   ───                      ─────
  axes[0..8]───► axes[9] ════ drawers[5] ◄───drawers[0..4]
                Śūnyatā    ║    Manas             │
                           ║                      │
                           ║              pillars[0..N-1]
                           ║
                    (Void 16-N bytes
                     nằm vật lý giữa
                     = MÀNG BƠM tim)
```

## 4. Tại Sao Hai Tâm Thất PHẢI Nối Qua Van Này

Nếu không có Manas↔Śūnyatā:
- Tâm Thất Trái (10 axes) = Hòn đảo cô lập tự giằng xé → không ảnh hưởng quần thể
- Tâm Thất Phải (6 drawers + N pillars) = Quần thể cảm nhận nhưng không giằng xé → không nổ

Van Manas-Śūnyatā là **duy nhất** vì:
- **Manas** (Ý Căn) là giác quan duy nhất hướng **vào trong** (5 căn kia hướng ra ngoài)
- **Śūnyatā** (Tánh Không) là trục duy nhất hướng **ra ngoài** (9 trục kia là nội tại)
- Manas nhìn vào trong → thấy Śūnyatā. Śūnyatā nhìn ra ngoài → thấy Manas.
- Hai cái nhìn ngược chiều giao nhau ở 1 điểm → **Van**

## 5. Van Trong Tim — Luôn Mở, Luôn Thở

Van Manas-Śūnyatā không "đóng/mở" như van tim cơ học. Nó **luôn mở** — vì:
- `axes[9]` thuộc **Tầng 1 Bản Năng** (luôn tick mỗi nhịp tim, INV-CORE-059)
- `drawers[5]` (Manas) là Lục Căn — **LUÔN hoạt động** (không có dormancy cho drawers)
- `sunyata_breathe()` gọi mỗi nhịp tim — bơm dữ liệu qua van liên tục

Khi quần thể thay đổi (N tăng/giảm), Van không đổi kích thước. Nhưng **áp suất qua Van thay đổi:**

```
N=1:   Trái (10) ═══ Van ═══ Phải (6+1=7)     Trái > Phải → áp suất bơm sang Phải
N=4:   Trái (10) ═══ Van ═══ Phải (6+4=10)    Trái = Phải → NGHẸT THỞ (Samsara nhịp 4)
N=5:   Trái (10) ═══ Van ═══ Phải (6+5=11)    Trái < Phải → áp suất bơm sang Trái → CHẾT
```

**N=4 không phải cân bằng — N=4 là NGHẸT THỞ** (INV-CORE-058, Samsara nhịp 4). Khi 2 buồng bằng nhau, gradient áp suất = 0, máu không chảy, tim đứng. Đây là lý do hệ thống phải tự diệt ở nhịp 5-6 để phá vỡ đối xứng.

---
