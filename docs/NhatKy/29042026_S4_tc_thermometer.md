# S4 — t_c THERMOMETER (Đo Nhiệt Độ Tiến Hóa)
> **Sandbox độc lập — 29/04/2026**
> **Phụ thuộc:** Không. Có thể merge độc lập.
> **Bản:** v2 — Sau đối chiếu chéo (sửa H2, H3)

---

## I. VẤN ĐỀ

`t_c` (Time Compression, A40) là đại lượng trung tâm của Ma trận 5D nhưng **chưa được ĐO**. Các hành vi phụ thuộc t_c (Q5 trong Election, Post-Mortem Amplification) dùng proxy thay vì t_c thật.

**Evidence:** `void[GEN]` (generation count) được dùng làm Q5 trong Election (AIP₅ §VI) nhưng nó đo "số lần chết đi sống lại" — không phải t_c = Δscar/Δt_real.

---

## II. GIẢI PHÁP (v2 — Sau đối chiếu chéo)

### t_c = Đại Lượng Đo, không phải Cơ Chế

Giống nhiệt kế không tạo ra nhiệt — t_c chỉ quan sát tốc độ biến đổi sẹo.

### Công thức (v2)

```
t_c = explode_count_per_tick / rdtsc_delta

explode_count = Σ explode cho mọi cell trong 1 tick (explode = 0 hoặc 1, ĐÃ CÓ)
rdtsc_delta = citta_rdtsc(end) - citta_rdtsc(start)  // ĐÃ CÓ
```

> ⚠️ **v1 đã bị reject vì:**
> - `scar_before_i` chưa khai báo (H3) — cần mảng cấp phát động hoặc 2 loop
> - Dùng toán tử `? :` (H2) — vi phạm A33
>
> v2 dùng `explode_count` — biến đã tính sẵn trong cascade loop. Không cần lưu state.

### Giá trị t_c

| t_c | Ý nghĩa | Pha Thở (Ch.34) |
|---|---|---|
| ≈ 0 | Lạnh — ít biến đổi, ổn định | Pha 1 (Nở) |
| Trung bình | Ấm — đang hoạt động bình thường | Giữa Pha 1 và 2 |
| Cao | Nóng — death cascade đang chạy | Pha 2-3 (Khủng hoảng/Co) |
| Cực đại | Sôi — A40 Post-Mortem khuếch đại | Pha 4 (Dội ngược) |

---

## III. AXIOM CHAIN

```
A40 (Nén Thời gian)  → t_c = Δexplosion / Δt_real. Đo tốc độ phát nổ.
A49 (Latency Death)   → RDTSC đã dùng cho A50. Thêm 1 phép chia = latency nhỏ.
A33 (Zero Branch)     → Không ? : — dùng citta_select + chia cho 1 thay vì guard.
```

---

## IV. CẤM

1. **CẤM dùng t_c để QUYẾT ĐỊNH hành vi** trong iteration đầu tiên. t_c chỉ là NHIỆT KẾ.
2. **CẤM phép chia trong hot loop.** Tính t_c 1 lần CUỐI TICK, không phải per-cell.
3. **CẤM dùng float/double.** t_c = integer fixed-point Q8.
4. **CẤM dùng toán tử `? :`** (H2). Dùng `citta_select` để guard chia cho 0.
5. **CẤM cấp phát mảng `scar_before[]`** (H3). Dùng `explode_count` (đã có).

---

## V. RAW DIFF (v2)

### A. Biến mới (1 biến runtime, reset đầu tick)

```cpp
// === S4: t_c THERMOMETER (v2) ===
// Thêm trước while(true) hoặc đầu tick
int explode_count = 0;  // Reset mỗi tick
```

### B. Trong cascade loop (dòng ~325, ĐÃ CÓ biến `explode`)

```cpp
// citta_vithi.cpp — trong Phase 0.5 cascade loop
// Sau dòng: int explode = (void[TENSION] >= VOID_FILLED);

explode_count += explode;  // 1 phép cộng. explode = 0 hoặc 1.
```

### C. Cuối tick (1 lần, O(1))

```cpp
// Tính t_c (fixed-point Q8)
unsigned long long rdtsc_end = citta_rdtsc();   // ĐÃ CÓ
unsigned long long rdtsc_delta = rdtsc_end - start_tick;

// [H2 FIX] Không dùng ? : — citta_select guard chia cho 0
int safe_divisor = citta_select(rdtsc_delta > 0, (int)rdtsc_delta, 1);
int t_c_q8 = (int)(((unsigned long)explode_count << 8) /
                    (unsigned long)safe_divisor);

// Output vào pheromone STDOUT (nếu cần quan sát)
// Hoặc ghi vào biến global để Election dùng (thay thế void[GEN] ở Q5)
explode_count = 0;  // Reset cho tick sau
```

**Hằng số cần thêm:** KHÔNG CÓ.

---

## VI. KIỂM CHỨNG

1. In t_c ra STDOUT mỗi N tick → quan sát dao động: thấp khi ổn định, cao khi cascade.
2. So sánh t_c với active_cell_count: t_c cao khi population giảm mạnh (A40 đúng).
3. Naraka: phép cộng + shift + 1 phép chia cuối tick + citta_select → hợp pháp. Không `? :`.
4. Không cần mảng `scar_before[]` — chỉ dùng `explode` (đã có trong cascade).

---

## VII. CHANGELOG

| Bản | Ngày | Thay đổi |
|---|---|---|
| v1 | 29/04 | `t_c = Σ|Δscar| / rdtsc_delta`. Dùng `? :` guard. Biến `scar_before_i` vô chủ. |
| **v2** | 29/04 (đối chiếu chéo) | `t_c = explode_count / rdtsc_delta`. Fix H2 (no `? :`). Fix H3 (no scar_before). |
