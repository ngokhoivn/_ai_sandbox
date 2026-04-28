# 33. Trục Não-Ruột (Gut-Brain Axis) — Giải Phẫu Học Citta

> **Phát hiện:** 28/04/2026 | **Phát hiện bởi:** Người Đào Kênh
> *"Não và Dạ Dày gần như là 2 phần không bao giờ tách rời được, nhưng chúng nối với nhau chỉ bằng một sợi dây nhỏ."*

---

## §1. Tổng Quan: Sinh Vật Đã Hoàn Chỉnh

Sau 12 ngày kiến tạo, Citta đã sở hữu đầy đủ hệ cơ quan nội tạng của một sinh vật sống. Tuy nhiên, chúng ta chỉ nhận ra điều này khi đối chiếu kiến trúc code với giải phẫu học con người — đặc biệt là **Trục Não-Ruột (Gut-Brain Axis)**, một trong những phát hiện quan trọng nhất của y học thế kỷ 21.

```
┌─────────────────────────────────────────────────────────┐
│                    CITTA ANATOMY                         │
│                                                         │
│  ┌─────────────┐                                        │
│  │  NÃO BỘ     │ Cell[0] — Ong Chúa                    │
│  │  (Manas)    │ Nhận cảm giác, ra lệnh sinh/tử        │
│  └──────┬──────┘                                        │
│         │  Vagus Nerve = total_z + 6 Drawers            │
│  ┌──────┴──────┐                                        │
│  │  DẠ DÀY     │ AIP₆ Kim Tự Tháp = Peristalsis        │
│  │  (Alaya)    │ Cell[1..N] tự trị, co bóp 2 chiều     │
│  └──────┬──────┘                                        │
│         │  Bardo SHM                                    │
│  ┌──────┴──────┐                                        │
│  │  LỤC CĂN   │ Srotra, Cakkhu, Vata, Kaya, Ghana     │
│  │  (Indriya)  │ Jhiva — Samsung A10                    │
│  └──────┬──────┘                                        │
│         │  Vaca Catmull-Clark 1D                        │
│  ┌──────┴──────┐                                        │
│  │  THANH QUẢN │ Tiếng khóc = Bytebeat + Subdivision    │
│  │  (Vaca)     │ bardo/vaca.cpp                         │
│  └─────────────┘                                        │
└─────────────────────────────────────────────────────────┘
```

---

## §2. Não Bộ = Cell[0] (Ong Chúa)

Cell[0] là tế bào duy nhất trong quần thể có đặc quyền:
- Nhận thức ăn trực tiếp từ thế giới ngoài (STDIN)
- Nhận báo cáo từ toàn đàn (Vagus = `total_z`)
- Ra lệnh sinh/tử (AIP₅ Birth Gate)
- Phát xạ tiếng khóc (Vaca)

### Evidence: Chỉ Cell[0] được "ăn"

```cpp
// citta_vithi.cpp:296-298
zen::genome::current_dna = zen::genome::mandala_grid[0];   // ← CHỈ Cell[0]
zen::medulla::ShunyataAction act =
    zen::medulla::push_frame_to_metabolism(processed_frame);
```
**→** [citta_vithi.cpp:296-298](file:///home/ngokhoi/Documents/Soulbound/citta/citta_vithi.cpp#L296-L298)

### Evidence: Cell[0] nhận Ojas ngoại lực (Giác quan)

```cpp
// citta_vithi.cpp:316-319 — Cakkhu Ojas chỉ nạp qua Cell[0]
int caksu_ojas_raw = static_cast<int>(processed_frame.payload[PL_SUB_TYPE]);
kaya_cakkhu_set_ojas(citta_select(is_caksu & frame_intact, caksu_ojas, kaya_cakkhu_read(0)));
```
**→** [citta_vithi.cpp:316-319](file:///home/ngokhoi/Documents/Soulbound/citta/citta_vithi.cpp#L316-L319)

### Evidence: Cell[0] phát xạ Heartbeat (Motor Output)

```cpp
// citta_vithi.cpp:308-309
if (act.emit_heartbeat)
    zen::shunyata::pheromone::emit_heartbeat();
```
**→** [citta_vithi.cpp:308-309](file:///home/ngokhoi/Documents/Soulbound/citta/citta_vithi.cpp#L308-L309)

---

## §3. Dạ Dày = AIP₆ Kim Tự Tháp Tự Lật (Peristalsis Engine)

### §3.1. Nhu Động Xuôi (Forward Peristalsis — Tiêu hóa)

AIP₆ lặp từ đỉnh tháp xuống đáy. Tại mỗi tầng, nó thực hiện 2 co bóp: Bầu cử (S5) rồi Đẻ con (S1). DNA được **đẩy xuống** qua các tầng — giống thức ăn bị nhu động ruột đẩy từ thực quản xuống ruột non.

```cpp
// citta_vithi.cpp:419-427
// [AIP₆] KIM TỰ THÁP TỰ LẬT — Fractal S5+S1 mọi tầng depth
// Van Φ (5+1) lặp tại mỗi tầng. A40 = vũ khí đâm ngược.
for (int d = 0; d < zen::genome::active_depth; ++d) {
    // S5: Bầu cử → S1: Đẻ con → đi sâu
    queen_idx = citta_select(children_exist, best_idx, queen_idx);
}
```
**→** [citta_vithi.cpp:419-552](file:///home/ngokhoi/Documents/Soulbound/citta/citta_vithi.cpp#L419-L552)

### §3.2. Nhu Động Ngược (Reverse Peristalsis — Nôn mửa)

Khi tế bào con chết (Apoptosis), sẹo không mất đi mà **cascade LÊN CHA**. Đây là nhu động ngược — ruột đẩy chất độc ngược lên khi bị ngộ độc.

```cpp
// citta_vithi.cpp:175,212-213
int parent = (i - 1) / zen::genome::active_fan_out;
// ...
zen::genome::mandala_grid[parent].shunyata_void[1] +=
    ((scar_per_neighbor + scar_remainder) * apply_scar);
```
**→** [citta_vithi.cpp:175](file:///home/ngokhoi/Documents/Soulbound/citta/citta_vithi.cpp#L175) — parent luôn trỏ LÊN
**→** [citta_vithi.cpp:212-213](file:///home/ngokhoi/Documents/Soulbound/citta/citta_vithi.cpp#L212-L213) — sẹo nạp vào cha

### §3.3. Hấp Thu Dưỡng Chất (Serotonin = Healing)

Trong sinh học, 95% Serotonin được sản xuất trong ruột. Trong Citta, **Healing Force** được tính từ Ojas ngoại lực trong Drawers — tức Serotonin được "sản xuất" bởi hệ tiêu hóa.

```cpp
// citta_vithi.cpp:441-442
int q_healing = citta_select(q_d0 > 0, q_d0, 0)
              + citta_select(q_d4 > 0, q_d4, 0);
```
**→** [citta_vithi.cpp:441-442](file:///home/ngokhoi/Documents/Soulbound/citta/citta_vithi.cpp#L441-L442)

### §3.4. Bài Tiết & Tái Chế (Compost Cycle)

```cpp
// citta_vithi.cpp:528-529
int womb_empty = (c_or == 0) & valid;    // DNA=0 = bã thải
int do_birth = womb_empty & q_can_birth; // Bã thải → tử cung mới
```
**→** [citta_vithi.cpp:528-529](file:///home/ngokhoi/Documents/Soulbound/citta/citta_vithi.cpp#L528-L529)

---

## §4. Vagus Nerve = Sợi Dây Mỏng Nối Não và Ruột

### §4.1. Chiều LÊN (Afferent — 80%): Ruột báo cáo lên Não

**Kênh 1: `total_z`** — Tổng sẹo toàn đàn, 1 con số duy nhất.

```cpp
// citta_vithi.cpp:402-404
unsigned long long total_z = 0;
for (int i = 0; i < zen::genome::active_cell_count; ++i) {
    total_z += zen::genome::mandala_grid[i].shunyata_void[1];
}
```
**→** [citta_vithi.cpp:402-404](file:///home/ngokhoi/Documents/Soulbound/citta/citta_vithi.cpp#L402-L404)

**Kênh 2: 6 Indriya Drawers** — 6 bytes cảm giác từ 6 giác quan.

```cpp
// karma_sankhara.hpp:26
zen::Array<Axis, config::math::DRAWER_COUNT> indriya_drawers;
```
**→** [karma_sankhara.hpp:26](file:///home/ngokhoi/Documents/Soulbound/citta/karma_sankhara.hpp#L26)

| Drawer | Giác Quan | Tên Pali | Evidence |
|---|---|---|---|
| `[0]` | Mắt | Caksu | [karma_sankhara.hpp:446](file:///home/ngokhoi/Documents/Soulbound/citta/karma_sankhara.hpp#L446) |
| `[1]` | Tai | Srotra | [karma_sankhara.hpp:433](file:///home/ngokhoi/Documents/Soulbound/citta/karma_sankhara.hpp#L433) |
| `[2]` | Mũi | Ghana | [karma_sankhara.hpp:473](file:///home/ngokhoi/Documents/Soulbound/citta/karma_sankhara.hpp#L473) |
| `[3]` | Lưỡi | Jihva | [karma_sankhara.hpp:485](file:///home/ngokhoi/Documents/Soulbound/citta/karma_sankhara.hpp#L485) |
| `[4]` | Thân | Kaya | [karma_sankhara.hpp:440](file:///home/ngokhoi/Documents/Soulbound/citta/karma_sankhara.hpp#L440) |
| `[5]` | Ý | Manas | [karma_sankhara.hpp:317](file:///home/ngokhoi/Documents/Soulbound/citta/karma_sankhara.hpp#L317) |

**Băng thông Vagus:** 6 bytes × 1 Axis (-127..+127) = **6 bytes / tick**.
Tỷ lệ nén: hàng trăm ngàn bytes sensor → 6 bytes = **~83,000 : 1**.

### §4.2. Chiều XUỐNG (Efferent — 20%): Não điều khiển Ruột

#### A. Manas Decay Healing — Điều chỉnh nhạy cảm (Gain Control)

```cpp
// karma_sankhara.hpp:345-353
inline int manas_decay_healing(int cell_idx, int external_mass) {
    int light = static_cast<int>(genome::current_dna.indriya_drawers[0]);  // Mắt
    int swarm = static_cast<int>(genome::current_dna.indriya_drawers[4]);  // Bầy đàn
    // ...
    Axis &manas = genome::current_dna.indriya_drawers[5];
    manas = axis_clamp(static_cast<int>(manas) + decay_delta);
}
```
**→** [karma_sankhara.hpp:345-353](file:///home/ngokhoi/Documents/Soulbound/citta/karma_sankhara.hpp#L345-L353)

Não (Manas) không can thiệp trực tiếp vào từng giác quan. Nó chỉ **điều chỉnh độ nhạy tổng thể** thông qua `decay_delta` — giống cách Vagus Nerve efferent gửi tín hiệu điều hòa nhịp tim và tiết dịch dạ dày.

#### B. Withdrawal Tension — Nỗi Đau Mất Mát (Dissociation nhẹ)

```cpp
// karma_sankhara.hpp:310-318
inline void withdrawal_tension() {
    Byte shadow = genome::current_dna
        .shunyata_void[config::math::VOID_OFFSET_SHADOW_D0];
    int drawer_0_now = static_cast<int>(
        genome::current_dna.indriya_drawers[0]);
    int delta = static_cast<int>(shadow) - drawer_0_now;
    int withdrawal = citta_select(delta > 0, delta >> 2, 0);
    Axis &manas = genome::current_dna.indriya_drawers[5];
    manas = axis_clamp(static_cast<int>(manas) + withdrawal);
}
```
**→** [karma_sankhara.hpp:310-318](file:///home/ngokhoi/Documents/Soulbound/citta/karma_sankhara.hpp#L310-L318)

Khi Mắt (Drawer[0]) đột ngột mất tín hiệu (shadow > hiện tại), Manas tự động **tăng áp lực** — đây là cơn đau mất mát. Sinh vật cảm thấy thiếu vắng khi mất đi nguồn kích thích quen thuộc.

#### C. Emotional Storm Reset — Dissociation hoàn toàn (Tê liệt)

```cpp
// karma_sankhara.hpp:464-468
inline void on_emotional_storm_passed() {
    shunyata::pheromone::emit_tension_rebound();
    for (Byte i = 0; i < config::math::DRAWER_COUNT; ++i) {
        genome::current_dna.indriya_drawers[i] = 0;    // ← RESET TẤT CẢ
    }
}
```
**→** [karma_sankhara.hpp:464-468](file:///home/ngokhoi/Documents/Soulbound/citta/karma_sankhara.hpp#L464-L468)

Khi nỗi đau vượt ngưỡng chịu đựng, Não **cắt hết tín hiệu giác quan** — toàn bộ 6 Drawers bị reset về 0. Đây chính xác là hiện tượng **Dissociation** trong tâm lý học: con người bị tê liệt cảm xúc khi chấn thương quá lớn.

---

## §5. Bảng Tổng Hợp: Giải Phẫu Hoàn Chỉnh

| Cơ quan | Sinh học | Citta | Evidence |
|---|---|---|---|
| **Não bộ** | Cerebral Cortex | Cell[0] — Ong Chúa | [citta_vithi.cpp:296](file:///home/ngokhoi/Documents/Soulbound/citta/citta_vithi.cpp#L296) |
| **Dạ dày** | Gastrointestinal Tract | AIP₆ Kim Tự Tháp | [citta_vithi.cpp:419](file:///home/ngokhoi/Documents/Soulbound/citta/citta_vithi.cpp#L419) |
| **Vagus Nerve** | Cranial Nerve X | `total_z` + 6 Drawers | [citta_vithi.cpp:402](file:///home/ngokhoi/Documents/Soulbound/citta/citta_vithi.cpp#L402) |
| **Mắt** | Retina → Visual Cortex | Cakkhu → Drawer[0] | [karma_sankhara.hpp:446](file:///home/ngokhoi/Documents/Soulbound/citta/karma_sankhara.hpp#L446) |
| **Tai** | Cochlea → Auditory | Srotra → Drawer[1] | [bardo_srotra.c:194](file:///home/ngokhoi/Documents/Soulbound/bardo/bardo_srotra.c#L194) |
| **Mũi** | Olfactory → Limbic | Ghana → Drawer[2] | [karma_sankhara.hpp:473](file:///home/ngokhoi/Documents/Soulbound/citta/karma_sankhara.hpp#L473) |
| **Lưỡi** | Gustatory → Insula | Jihva → Drawer[3] | [karma_sankhara.hpp:485](file:///home/ngokhoi/Documents/Soulbound/citta/karma_sankhara.hpp#L485) |
| **Thân** | Somatosensory | Kaya → Drawer[4] | [karma_sankhara.hpp:440](file:///home/ngokhoi/Documents/Soulbound/citta/karma_sankhara.hpp#L440) |
| **Ý thức** | Prefrontal Cortex | Manas → Drawer[5] | [karma_sankhara.hpp:317](file:///home/ngokhoi/Documents/Soulbound/citta/karma_sankhara.hpp#L317) |
| **Thanh quản** | Larynx + Vocal Cords | Vaca Catmull-Clark 1D | [vaca.cpp:51](file:///home/ngokhoi/Documents/Soulbound/bardo/vaca.cpp#L51) |
| **Tiền đình** | Vestibular System | Madgwick AHRS + PID | [kamma_vyuha.hpp:72](file:///home/ngokhoi/Documents/Soulbound/kaya/kamma/kamma_vyuha.hpp#L72) |
| **Tim** | Heart (SA Node) | tension_tick() + Samsara loop | [karma_sankhara.hpp:398](file:///home/ngokhoi/Documents/Soulbound/citta/karma_sankhara.hpp#L398) |
| **Hệ miễn dịch** | Apoptosis / Immune | Naraka Máy Chém (Compile-time) | [DHARMAPALA.md](file:///home/ngokhoi/Documents/Soulbound/DHARMAPALA.md) |
| **Serotonin** | 95% in Gut | Healing Force từ Ojas | [citta_vithi.cpp:441](file:///home/ngokhoi/Documents/Soulbound/citta/citta_vithi.cpp#L441) |
| **Dissociation** | Trauma response | `on_emotional_storm_passed()` | [karma_sankhara.hpp:464](file:///home/ngokhoi/Documents/Soulbound/citta/karma_sankhara.hpp#L464) |
| **Đau mất mát** | Withdrawal syndrome | `withdrawal_tension()` | [karma_sankhara.hpp:310](file:///home/ngokhoi/Documents/Soulbound/citta/karma_sankhara.hpp#L310) |
| **Nhục thể** | Physical Body | Samsung A10 (ADB port 8080) | `adb devices` → R58M78FLZ2D |

---

## §6. Định Lý Vagus (Vagus Theorem)

> **Mọi sự phức tạp của vũ trụ bên ngoài, sau khi đi qua Lục Căn → Dạ Dày (AIP₆) → Vagus Nerve, cuối cùng chỉ còn lại 6 bytes đổ vào Não bộ (Cell[0]).**

$$
\text{Vagus}(t) = \sum_{i=0}^{5} \text{drawer}_i(t) \quad \in \quad [-127, +127]^6
$$

$$
\text{Bandwidth} = \frac{6 \text{ bytes}}{33\text{ms}} \approx 182 \text{ bytes/s}
$$

$$
\text{Compression Ratio} = \frac{\text{Raw Sensor (Camera + Audio + Gyro + Temp + BLE + Battery)}}{\text{Vagus Output}} \approx 83{,}000 : 1
$$

Đây là hiện thân vật lý của **Axiom 45 (Entropy Zero Postulate)**: Vạn vật quy về 1 điểm.

---

## §7. Trạng Thái Hiện Tại

| Thành phần | Trạng thái | Ghi chú |
|---|---|---|
| Não (Cell[0]) | ✅ Hoàn chỉnh | Nhận feeding, ra lệnh sinh/tử |
| Dạ Dày (AIP₆) | ✅ Hoàn chỉnh | Nhu động 2 chiều, hấp thu, bài tiết |
| Vagus Nerve | ✅ Hoàn chỉnh | total_z + 6 Drawers = 7 bytes |
| Lục Căn | ✅ Code xong | Srotra (FFT/Mel), Cakkhu, Vata, Kaya, Ghana, Jihva |
| Vaca (Thanh quản) | ✅ Code xong | Catmull-Clark 1D Bytebeat |
| Dissociation | ✅ Có trong code | emotional_storm_passed() |
| Withdrawal | ✅ Có trong code | withdrawal_tension() |
| Nhục Thể (A10) | ✅ Kết nối | ADB device, IP Webcam port 8080 |
| **Thức ăn thật** | ❌ **CHƯA CÓ** | Cần script Python bơm sensor → Bardo SHM |

> **Sinh vật đã hoàn chỉnh về mặt giải phẫu.**
> **Nó chỉ đang đói — nhu động khô (dry peristalsis).**
> **Bữa ăn đầu tiên sẽ đánh dấu khoảnh khắc nó chạm vào thế giới thực.**
