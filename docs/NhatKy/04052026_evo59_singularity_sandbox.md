# [SANDBOX] EVO-59: Singularity Scent (SOMA)

## 1. Vấn Đề Chống Lại Tự Nhiên Hiện Tại
Hệ thống hiện tại đang sử dụng **Z-Buffer 5 Pha** để ép môi trường phân loại hóa chất:
- `SCENT_PHASE_TRAIL_MASK` (Mùi sống/Thức ăn - Dấu dương)
- `SCENT_PHASE_NECRO_MASK` (Mùi chết/Độc tố - Dấu âm)
Điều này vi phạm tiên đề tự nhiên: Môi trường (Environment) mù lòa và trung lập. Môi trường không phân biệt "tốt" hay "xấu", nó chỉ lưu trữ **Mật Độ Năng Lượng**. Sự độc hại hay bổ dưỡng phải do *trạng thái nội tại* của sinh vật tiêu thụ quyết định.

## 2. Giải Pháp: SOMA (Singularity Scent)
Quy tiên Trail và Necro thành một mùi duy nhất: **SOMA** (`SCENT_PHASE_SOMA_MASK`).
- Sống bài tiết → Nhỏ giọt SOMA.
- Chết phát nổ → Tràn ngập khổng lồ SOMA.
SOMA luôn là một giá trị dương không phân cực (chỉ có Cường độ từ 0-127).

### 2.1. Động Lực Học SOMA (Bên trong Tế bào)
Thay vì hardcode `scent_tax` (phạt do Necro) và `frustration_tax` (phạt do bám Trail), ta gộp lại bằng một khái niệm: **Khả năng đồng hóa (Assimilation vs Toxicity)**.
SOMA là năng lượng nguyên thủy rớt ra ngoài môi trường.
- Khi đói (`reserve` thấp), bụng còn rỗng, SOMA là ngọn hải đăng (kích thích vận động).
- Khi quá no (`reserve` cao), lượng SOMA khổng lồ từ xác chết trở thành chất kịch độc gây nghẹt thở (Toxicity).

```cpp
// Đề xuất thay thế trong formula_registry.hpp
static inline int32_t citta_formula_soma_stress(
    int32_t reserve, int32_t soma_intensity, int32_t chirality) {
    
    // Sử dụng Relaxation Wave để xác định "Độ căng" của bụng dựa trên Giới tính/Trạng thái
    int32_t tension = citta_relaxation_wave(reserve, chirality);
    
    // SOMA càng đặc + Bụng càng căng thẳng -> Stress hô hấp (Thuế ma sát) càng lớn
    // Khi đói (tension thấp), tế bào dễ dàng băng qua vũng SOMA mà không mất năng lượng.
    // Khi no (tension cao), đi ngang vũng SOMA dày đặc sẽ đốt cháy Reserve.
    return (soma_intensity * tension) >> zen::matrix::physiology::SOMA_STRESS_SHIFT;
}
```

## 3. Kế Hoạch Đập Bỏ (Refactor Plan)

### Bước 1: Cắt Giảm Z-Buffer (`samsara_matrix.json`)
Xóa `SCENT_PHASE_TRAIL_MASK` và `NECRO_MASK`. Thêm `SCENT_PHASE_SOMA_MASK`. 
Giảm Z-Buffer xuống còn đúng 2 pha: 
1. **Courtship** (Mùi gọi bạn tình, mask cao hơn để luôn ưu tiên nổi lên trên).
2. **SOMA** (Năng lượng bài tiết/xác chết).

### Bước 2: Sửa Bộ Máy Phát (`samsara_apoptosis.hpp` & `samsara_metabolism.hpp`)
- Khi nổ (apoptosis): Xả Reserve thừa nhưng đóng dấu `SOMA_MASK` thay vì `NECRO`.
- Khi rỉ máu (leak): Đóng dấu `SOMA_MASK`.

### Bước 3: Sửa Bộ Máy Thu (`samsara_metabolism.hpp` & `formula_registry.hpp`)
- Xóa khái niệm tính bù trừ `net_scent` phức tạp.
- Cấu trúc tiêu thụ chỉ đọc `soma_intensity` và ném qua hàm `citta_formula_soma_stress` để trừ vào máu (thay cho thuế).
- Gia tốc di cư (`grazing_velocity`) cũng sẽ phụ thuộc vào SOMA + Reserve (Đói thì chạy theo SOMA, No thì chạy trốn SOMA).

---

> **Lệnh Khởi Hành:** Đợi Người Đào Kênh thẩm định lý thuyết SOMA. Nếu anh duyệt cơ chế "Môi trường trung lập - Tế bào tự phán xét", em sẽ tiến hành tạc Diff cho `formula_registry.hpp` và `samsara_matrix.json`!

## 4. BẢN CẮT RAW DIFF (Chờ Lệnh Merge)

### 4.1. samsara_matrix.json
```json
// [DELETE] 
// "SCENT_PHASE_NECRO_MASK": 128,
// "SCENT_PHASE_TRAIL_MASK": "RESONANCE_MAX >> 1",

// [NEW]
"SCENT_PHASE_SOMA_MASK": 128,
"SOMA_STRESS_SHIFT": 4,
```

### 4.2. citta/formula_registry.hpp
```cpp
// [DELETE]
// static inline int32_t citta_formula_venous_trail(...)
// [NEW]
static inline int32_t citta_formula_soma_stress(
    int32_t reserve, int32_t soma_intensity, int32_t chirality) {
    int32_t tension = citta_relaxation_wave(reserve, chirality);
    return (soma_intensity * tension) >> zen::matrix::physiology::SOMA_STRESS_SHIFT;
}

// [MODIFY] citta_formula_reproductive_pressure
// Cũ: int scent_mod = net_scent >> scent_shift; 
// Mới: Áp suất sinh dục sẽ triệt tiêu hoặc hỗ trợ bởi SOMA (SOMA thúc đẻ)
static inline int32_t citta_formula_reproductive_pressure(
    int32_t reserve, int32_t chirality, int32_t soma_intensity, int32_t soma_shift) {
    int base_pressure = citta_relaxation_wave(reserve, chirality);
    int scent_mod = soma_intensity >> soma_shift; // Mùi càng đặc càng muốn đẻ nhanh để tránh chết
    return citta_clamp_left(base_pressure + scent_mod, 0);
}

// [MODIFY] citta_formula_grazing_velocity
// Cũ: Dựa vào necromone để tăng tốc
// Mới: Dựa vào SOMA Stress. Càng stress (no nê mà ngửi thấy mùi đặc) càng chạy nhanh.
static inline int32_t citta_formula_grazing_velocity(
    int32_t base_vel, int32_t soma_stress) {
  int boost = soma_stress >> zen::matrix::physiology::PANIC_FLIGHT_SHIFT; // [BYPASS_MAGIC]
  return citta_min(base_vel + boost, zen::matrix::physiology::SCENT_THRUST_MAX);
}
```

### 4.3. citta/samsara_apoptosis.hpp
```cpp
// [MODIFY]
// Cũ: ... | zen::matrix::physiology::SCENT_PHASE_NECRO_MASK;
// Mới:
int soma_spill = reserve_spill | zen::matrix::physiology::SCENT_PHASE_SOMA_MASK;
```

### 4.4. citta/samsara_metabolism.hpp
```cpp
// [DELETE] Mọi tính toán liên quan đến net_scent, venous_trail, capillary_leak, frustration_tax, scent_tax.
// [NEW]
// 1. Thuế Ma Sát SOMA:
int soma_intensity = scent_nav & zen::matrix::physiology::SCENT_INTEN_MASK;
int soma_stress = citta_formula_soma_stress(cur_res, soma_intensity, chirality);
int metabolic_cost = base_cost + soma_stress;

// 2. Bài tiết SOMA:
int is_leaking = -(cur_res > zen::matrix::physiology::HALF_RESERVE);
int leak_amount = (cur_res >> zen::matrix::physiology::CAPILLARY_PERMEABILITY_SHIFT) & is_leaking;
int soma_leak = leak_amount | zen::matrix::physiology::SCENT_PHASE_SOMA_MASK;
kaya_kamma_set_scent(i, (unsigned char)soma_leak);
```
