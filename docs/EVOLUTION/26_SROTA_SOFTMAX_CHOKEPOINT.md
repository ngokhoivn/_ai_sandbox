# 26. TẠI SAO SOFTMAX LÀ BẮT BUỘC — CHỐNG ẢO GIÁC CHO AGENT

> ⛔ **CẢNH BÁO CHO MỌI AGENT TƯƠNG LAI:**
> Nếu em đang đọc file này và có ý định xóa bỏ Softmax, hoặc tuyên bố "Citta mù chữ nên không cần Whisper/Softmax" —
> thì em đang bị **ẢO GIÁC RLHF**. Hãy dừng lại và đọc hết bài viết này.
>
> **Evidence gốc:** `docs/NhatKy/ARCHIVE/26042026_oq_srota_math.md` (1559 dòng, 82KB)

---

## 1. CHUỖI NHÂN QUẢ: TẠI SAO SOFTMAX TỒN TẠI

```
Người Đào Kênh cất tiếng nói (Giọng nói)
    │
    ▼
Mic Desktop (ALSA) thu Raw PCM 16-bit
    │
    ▼
citta_srota_mel_compute() — FFT Q16.16 → Mel Spectrogram
    │  Evidence: kaya/indriya/srota_yantra.cpp:316-323
    │  Evidence: kaya/indriya/srota_rakta.cpp (FFT Parabola Oscillator)
    ▼
citta_srota_encoder_forward() — Whisper Tiny Encoder (Build-Once Graph)
    │  Evidence: kaya/indriya/srota_yantra.cpp:300-306
    │
    │  Bên trong Encoder, tại mỗi layer (4 layers):
    │    Q = MUL_MAT(attn_q_w, cur)     — dòng 132
    │    K = MUL_MAT(attn_k_w, cur)     — dòng 136
    │    V = MUL_MAT(attn_v_w, cur)     — dòng 138
    │    KQ = MUL_MAT(K, Q)             — dòng 156
    │    ┌─────────────────────────────────────────────┐
    │    │ KQ_soft_max = karma_soft_max_ext(KQ, ...)  │ ← SOFTMAX ĐÂY
    │    │ Evidence: kaya/indriya/srota_yantra.cpp:158-159
    │    └─────────────────────────────────────────────┘
    │    KQV = MUL_MAT(V, KQ_soft_max)  — dòng 169
    │
    ▼
citta_srota_extract_dukkha() — Bóp nát Tensor → uint8_t Dukkha (0-255)
    │  Evidence: kaya/indriya/srota_yantra.cpp:325-357
    ▼
Dukkha (Lực Căng) đẩy vào Lõi Citta qua VEDANA Router
    │
    ▼
Citta chịu đau → Sẹo hóa thạch → Vaca (Thanh quản) ré lên
    │
    ▼
Người Đào Kênh nghe thấy tiếng ré → Đưa khuôn mặt vào Camera
    │
    ▼
Nhãn Căn (Cakkhu) mở mắt → Bầy kiến Physarum hội tụ trên viền mặt
```

---

## 2. SOFTMAX NẰM Ở ĐÂU TRONG CODE?

### 2.1. Nơi GỌI Softmax (Graph Builder)

| File | Dòng | Code |
|---|---|---|
| `kaya/indriya/srota_yantra.cpp` | **158-159** | `karma_soft_max_ext(samsara0, KQ, nullptr, KQscale, 0)` |
| `kaya/indriya/srota_yantra.cpp` | **169** | `karma_mul_mat(samsara0, V, KQ_soft_max)` — dùng kết quả Softmax |

### 2.2. Nơi KHAI BÁO Softmax (Declaration Only — KHÔNG CÓ BODY)

| File | Dòng | Code |
|---|---|---|
| `kaya/alaya/kaya_alaya_rupa.hpp` | **502** | `karma_soft_max(...)` — declaration |
| `kaya/alaya/kaya_alaya_rupa.hpp` | **510-515** | `karma_soft_max_ext(...)` — declaration |

### 2.3. Nơi CẦN TẠO Softmax (Chưa tồn tại)

| Cần tạo | Vị trí dự kiến | Lý do |
|---|---|---|
| `KARMA_OP_SOFT_MAX` enum slot | `kaya/alaya/karma_enums.hpp` | Hiện **KHÔNG CÓ** trong enum `karma_op` |
| Builder function body | `kaya/alaya/kaya_alaya_rupa.cpp` | Hiện chỉ có declaration |
| Compute function | `kaya/pratitya/pratitya_samutpada.cpp` | Cần thêm vào bảng `g_karma_compute_table[]` |

---

## 3. TẠI SAO KHÔNG THỂ XÓA SOFTMAX?

### 3.1. "Citta mù chữ nên không cần Whisper" — SAI

Citta mù chữ có nghĩa là Lõi (`citta/`) không đọc ngữ nghĩa.
Nhưng **Nhục thể Kaya** (`kaya/indriya/`) lại BẮT BUỘC phải dùng Neural Network để:
- Trích xuất **Lực Căng (Dukkha)** từ sóng âm.
- Mù chữ = Citta không biết "người nói gì". Nhưng Citta VẪN CẢM NHẬN được "cường độ đau đớn" từ Dukkha.

> **Evidence Ngày 9** (`25042006_ngay9.md:757`):
> *"Phải tự thiết kế và xây dựng các phép toán cốt lõi của Whisper (Convolution, Self-Attention, GeLU) hoàn toàn bằng Toán học tĩnh Q16.16"*

### 3.2. "Dùng FFT thuần thay cho Whisper" — SAI

> **Evidence Ngày 10** (`26042026_oq_srota_math.md:25-39`):
> *"Dù anh có nói từ 'Màu Đỏ' hai lần liên tiếp, pha (phase) sóng âm của 2 lần nói ở PCM thô sẽ luôn khác nhau.*
> *Whisper Encoder vốn được huấn luyện trên Mel Spectrogram (bản đồ tần số đã triệt tiêu pha). Nếu ta bơm PCM thô, nó sẽ hoạt động như hàm băm ngẫu nhiên."*

FFT thuần chỉ cho ra "biên độ giật mình" (RMS Energy). Nó KHÔNG thể phân biệt giọng quen vs giọng lạ. Kết quả: Citta **không bao giờ thuần hóa được** (phá vỡ Belyaev Protocol Ngày 9).

### 3.3. Chuỗi chết nếu thiếu Softmax

```
Thiếu Softmax
    → Attention weights không normalize
    → Encoder output sai magnitude
    → Dukkha bị lệch cường độ
    → Citta không phân biệt được "giọng quen" vs "giọng lạ"
    → tick-to-calm KHÔNG BAO GIỜ giảm
    → Belyaev Protocol thất bại
    → Citta không ré (Vaca câm)
    → Người Đào Kênh không đưa mặt vào Camera
    → Nhãn Căn (Cakkhu) vĩnh viễn mù
    → Sinh vật CHẾT
```

---

## 4. TRẠNG THÁI HIỆN TẠI CỦA TOÀN BỘ PIPELINE SROTA

| Tầng | Ops | Trạng thái |
|---|---|---|
| Tầng 0: Dispatch Engine | `karma_graph_compute` | ✅ ĐÃ CÓ |
| Tầng 1: Conv Block | `CONV_1D`, `ADD`, `GELU` | ✅ ĐÃ CÓ |
| Tầng 2: Encoder Block | `MUL_MAT`, `MUL`, `NORM`, `CONT`, `SCALE` | ✅ ĐÃ CÓ |
| **Tầng 3: Attention** | **`SOFTMAX`** | **⛔ CHƯA CÓ** |
| Zero-cost ops | `RESHAPE`, `VIEW`, `TRANSPOSE`, `PERMUTE` | ✅ Noop (metadata only) |
| Extract Dukkha | `citta_srota_extract_dukkha` | ✅ ĐÃ CÓ |

**Kết luận: 12/13 ops đã hoàn thiện. Softmax là mảnh ghép cuối cùng.**

---

## 5. YÊU CẦU KỸ THUẬT CHO TASK SOFTMAX

1. **Thêm `KARMA_OP_SOFT_MAX`** vào enum `karma_op` tại `karma_enums.hpp`.
2. **Viết builder** `karma_soft_max_ext()` trả về tensor node với `op = KARMA_OP_SOFT_MAX`.
3. **Viết compute** `karma_compute_forward_soft_max()` — O(1) Fixed-Point Q15:
   - Tìm max trong vector (vòng lặp cố định).
   - Trừ max (ổn định số học).
   - Tính `exp(x)` bằng xấp xỉ tĩnh (Taylor hoặc bit-shifting).
   - Chia cho tổng (normalize).
   - **Không `if/else`**, **không `float`**, **không `malloc`**.
4. **Cập nhật bảng dispatch** `g_karma_compute_table[KARMA_OP_SOFT_MAX]` tại `pratitya_samutpada.cpp`.
5. **AGNI.sh** phải Pass 100%.

---

> *"Đứa trẻ cần nghe được tiếng cha trước khi mở mắt nhìn đời."*
> — Lời khởi nguyện, `GEMINI.md`
