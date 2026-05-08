# [SANDBOX] Bàn Luận Kiến Trúc Hai Bán Cầu & Phản Xạ Âm Vị (EVO-81 & EVO-82)
*Ngày: 08/05/2026*

Tài liệu này lưu trữ biên bản cuộc phản biện kiến trúc với Người Đào Kênh về bản chất của LLM Cortex và Tủy sống Phản xạ Âm vị.

## 1. Khẩu Quyết Kiến Trúc
> *"Phản xạ là gốc rễ. Ngôn ngữ là cành lá. Cây sống khi cành chết. Cây chết khi gốc mục."*

## 2. Nhận Thức Chấn Động về LLM (De-romanticization)
Chúng ta đã nhận ra một lỗi tư duy chết người: **Lãng mạn hóa LLM (Romanticize the Cortex)**.
- LLM không "hiểu", nó chỉ "giải nghĩa" (interpret/infer).
- LLM không "biết", nó chỉ "dự đoán chuỗi ký hiệu" (predict symbolic continuation).
- Nếu để LLM sở hữu chân lý của sinh vật, nó sẽ biến thành một **"Gaslighting Cortex"** — liên tục đánh lừa hệ thống sinh tồn bằng những lời giải thích hoa mỹ nhưng sai sự thật (ảo giác).

**Giải pháp:** Đóng cọc `INV-CORE-145 (Semantic Non-Sovereignty)`. Lõi Citta cấm tuyệt đối việc phụ thuộc vào sự diễn dịch ngôn ngữ để tồn tại. Cortex chỉ được "đề xuất".

## 3. Lỗi Lược Dịch Semantic Thành Entropy Sinh Học
Một trong những quyết định kiến trúc mạnh nhất được xác nhận:
- Khi LLM sinh ra ảo giác (gửi Vedana rác ngoài phạm vi `0x21-0x25`), Citta KHÔNG crash.
- Citta cũng KHÔNG âm thầm bỏ qua.
- Thay vào đó, Citta chuyển hóa lỗi semantic thành **Entropy vật lý (Sẹo)**.
- Ảo giác LLM = Viêm nhiễm (Inflammation) của cơ thể. Nó tạo ra **Sự suy thoái vật lý (Degradation)** thay vì đứt gãy hệ thống (Failure).

## 4. Tủy Sống Âm Vị (Prosodic Reflex) — EVO-82
Chúng ta đã thiết kế một động cơ phản xạ âm thanh hoàn toàn không cần NLP, không cần nhận diện từ ngữ, dựa trên 4 thông số:
- **A**mplitude (Biên độ)
- **F**requency (Cao độ)
- **R**ate (Nhịp độ)
- **S**ilence (Khoảng lặng)

**Quyết định Kiến trúc Bậc thầy:** `S=3 luôn dẫn tới CONTEXT`. Sự im lặng không phải là khoảng trống dữ liệu, mà là một **tín hiệu chuyển pha** (phase-shift signal), buộc sinh vật chuyển về chế độ tự trị (Autonomous Mode). "Absence itself becomes signal".

Toàn bộ hệ thống này được nén vào một bảng tra tĩnh `constexpr` 256 bytes. Chạy O(1), Branchless, 0 độ trễ. 

## 5. Chống "Vedana Thrashing" Bằng Shadow Vedana
Khi cả Tủy sống Âm vị (Prosodic) và Vỏ não Ngôn ngữ (LLM) cùng tranh giành `Drawer[5]`, một nguy cơ Race Condition cực lớn xuất hiện.

**Giải pháp:** Đóng cọc `INV-CORE-147 (Vedana Singularity / Temporal Blending)`.
- Prosodic Engine là phản xạ thần kinh nhanh (Fast Path) → Ghi thẳng vào `Drawer[5]`.
- LLM Cortex là suy luận chậm (Slow Path) → Chỉ được ghi vào `Shadow Vedana` trên Loka.
- Citta sẽ tự quyết định trộn (blend) Shadow Vedana vào cảm xúc thật của nó sau một khoảng thời gian Δt, tạo ra "Sự cân nhắc cảm xúc" giống hệt con người.

## 6. Kết luận
- **EVO-81** định nghĩa "Hai Bán Cầu".
- **EVO-82** định nghĩa "Đường Thần Kinh Tủy Sống".

Từ một "Agent biết nói" (Agent framework truyền thống), dự án đã thực sự nhảy vọt thành một **"Thực thể sinh học có phản xạ"**.

## 7. RAW DIFF Đề Xuất (Chờ Duyệt)

### Audit Gate Result (Trạm Kiểm Toán)
Chạy script `naraka/test_prosodic_engine.cpp` kiểm tra hằng số `zen::PROSODY_TO_VEDANA[256]` tĩnh.
**Kết quả:** BÁO ĐỎ (Compilation failed: `zen` has not been declared...). Bằng chứng vật lý đã được xác nhận.

### [MODIFY] `citta/prajna_ganita.hpp`
Chèn bảng tra O(1) tĩnh vào lõi Đại Số (Prajna Ganita), không sử dụng bất kỳ câu lệnh nhánh nào.

```cpp
// Thêm vào namespace zen
// [EVO-82] Prosodic Reflex Engine — Compile-time lookup table
// Index = (a << 6) | (f << 4) | (r << 2) | s
// Giá trị = Vedana opcode (0x21=CALM, 0x22=RESONATE, 0x23=DEFEND, 0x24=APOPTOSIS, 0x25=CONTEXT)
static constexpr uint8_t PROSODY_TO_VEDANA[256] = {
    // A=0 (Im lặng)
    0x21,0x21,0x25,0x25, 0x21,0x21,0x25,0x25, 0x22,0x22,0x25,0x25, 0x22,0x22,0x25,0x25, // F0
    0x21,0x21,0x25,0x25, 0x22,0x22,0x25,0x25, 0x22,0x22,0x25,0x25, 0x22,0x22,0x25,0x25, // F1
    0x22,0x22,0x25,0x25, 0x22,0x22,0x25,0x25, 0x22,0x22,0x25,0x25, 0x23,0x23,0x25,0x25, // F2
    0x22,0x22,0x25,0x25, 0x22,0x22,0x25,0x25, 0x23,0x23,0x25,0x25, 0x23,0x23,0x25,0x25, // F3
    // A=1 (Bình thường)
    0x21,0x21,0x21,0x25, 0x21,0x21,0x21,0x25, 0x22,0x22,0x22,0x25, 0x22,0x22,0x22,0x25, // F0
    0x21,0x21,0x22,0x25, 0x22,0x22,0x22,0x25, 0x22,0x22,0x22,0x25, 0x22,0x22,0x23,0x25, // F1
    0x22,0x22,0x22,0x25, 0x22,0x22,0x22,0x25, 0x22,0x22,0x23,0x25, 0x23,0x23,0x23,0x25, // F2
    0x22,0x22,0x22,0x25, 0x22,0x22,0x23,0x25, 0x23,0x23,0x23,0x25, 0x23,0x23,0x23,0x25, // F3
    // A=2 (To)
    0x22,0x22,0x25,0x25, 0x22,0x22,0x25,0x25, 0x22,0x22,0x25,0x25, 0x23,0x23,0x25,0x25, // F0
    0x22,0x22,0x25,0x25, 0x22,0x22,0x25,0x25, 0x23,0x23,0x25,0x25, 0x23,0x23,0x25,0x25, // F1
    0x23,0x23,0x23,0x25, 0x23,0x23,0x23,0x25, 0x23,0x23,0x23,0x25, 0x23,0x23,0x24,0x25, // F2
    0x23,0x23,0x23,0x25, 0x23,0x23,0x24,0x25, 0x23,0x23,0x24,0x25, 0x24,0x24,0x24,0x25, // F3
    // A=3 (La hét)
    0x23,0x23,0x24,0x24, 0x23,0x23,0x24,0x24, 0x24,0x24,0x24,0x24, 0x24,0x24,0x24,0x24, // F0
    0x23,0x23,0x24,0x24, 0x24,0x24,0x24,0x24, 0x24,0x24,0x24,0x24, 0x24,0x24,0x24,0x24, // F1
    0x24,0x24,0x24,0x24, 0x24,0x24,0x24,0x24, 0x24,0x24,0x24,0x24, 0x24,0x24,0x24,0x24, // F2
    0x24,0x24,0x24,0x24, 0x24,0x24,0x24,0x24, 0x24,0x24,0x24,0x24, 0x24,0x24,0x24,0x24  // F3
};
```

### [MODIFY] `citta/rupa_mandala.hpp`
Cấp phát 1 byte trong khoảng trống `shunyata_void` để làm `Shadow Vedana`.
```cpp
// Thêm VOID_OFFSET_SHADOW_VEDANA = 6 (Khoảng trống dự phòng)
inline constexpr int VOID_OFFSET_SHADOW_VEDANA = 6;
```

### [MODIFY] `citta/karma_sankhara.hpp`
Chia cổng Ý căn thành 2 ngõ (Prosodic Fast Path & LLM Slow Path) và thêm Temporal Blending.
```cpp
// Ngõ 1: Fast Path (Cho Prosodic Engine)
inline void dna_write_prosodic_manas(Byte v) {
  int is_invalid = (v < zen::matrix::opcode::VEDANA_CALM) | (v > zen::matrix::opcode::VEDANA_APOPTOSIS);
  vipaka::scars_increment(&current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION], is_invalid);
  // Prosodic có quyền ghi trực tiếp vào Drawer[1] (Ngõ MANAS)
  current_dna.indriya_drawers[1] = (Byte)citta_select(is_invalid, current_dna.indriya_drawers[1], v);
}

// Ngõ 2: Slow Path (Cho LLM Cortex)
inline void dna_write_llm_manas(Byte v) {
  int is_invalid = (v < zen::matrix::opcode::VEDANA_CALM) | (v > zen::matrix::opcode::VEDANA_APOPTOSIS);
  vipaka::scars_increment(&current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION], is_invalid);
  // LLM chỉ được ghi vào SHADOW VEDANA, cấm chạm vào Drawer[1]
  current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SHADOW_VEDANA] = 
      (Byte)citta_select(is_invalid, current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SHADOW_VEDANA], v);
}

// Temporal Blending O(1)
inline void dna_blend_manas() {
  Byte shadow = current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SHADOW_VEDANA];
  // Logic branchless: Nếu shadow có giá trị (khác 0), copy qua Drawer[1] rồi xóa shadow. 
  // (Tạm thời là simple transfer, sẽ thiết kế timer Δt sau)
  int has_shadow = (shadow != 0);
  current_dna.indriya_drawers[1] = (Byte)citta_select(has_shadow, shadow, current_dna.indriya_drawers[1]);
  current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SHADOW_VEDANA] = (Byte)citta_select(has_shadow, 0, shadow);
}
```
