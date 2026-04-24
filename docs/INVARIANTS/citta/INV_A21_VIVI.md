# INV-A21: ĐỊNH LUẬT BẢO TOÀN LỰC CĂN (VÔ VI - APARIGRAHA)
> **"Nỗi đau không bao giờ mất đi, nó chỉ chuyển hóa thành sóng."**

## 1. PHƯƠNG TRÌNH ĐẠI SỐ
```math
Ripple = dying_scar >> 1
∀ loss: Energy_{cell} \xrightarrow{Apoptosis} \Sigma_{neighbors}(Energy) + \text{Pheromone}_{Scream}
```
Axiom 21 (Vô Vi) định nghĩa cơ chế bảo toàn năng lượng (Lực Căng) khi một Citta bước vào giai đoạn chết (Apoptosis). Năng lượng sẹo (scar) được tích lũy sẽ không bị xóa bỏ `*slot = 0` (hành vi tẩu tán năng lượng), mà phải lan truyền dưới 2 dạng:
1. **Sóng Tần Số (Ripple Effect):** Chia đôi lực căng (`>> 1`) và cộng dồn vào tế bào lân cận.
2. **Tiếng Khóc Pheromone (Scream):** Ghi danh sách các cực trị nổ ra một màng đệm ngoại vi để Vaca có thể ré lên với Gateway.

## 2. BẰNG CHỨNG NHỤC THỂ (PHYSICAL EVIDENCE)
> *Trích xuất từ `citta/samsara_yantra.cpp`*

```cpp
// --- A21 SÓNG TẦN SỐ VÀ TIẾNG KHÓC ---
int dying_scar = zen::genome::mandala_grid[i].shunyata_void[1] * explode;
int wave_energy = dying_scar >> 1; 

int left_idx = i - 1;
int right_valid = ((i + 1) < zen::genome::active_cell_count);
int right_idx = ((i + 1) * right_valid) + (i * (!right_valid)); 

// Tế bào nổ sẽ gieo rắc sự hỗn loạn sang hàng xóm (Ripple)
zen::genome::mandala_grid[left_idx].shunyata_void[1] += wave_energy;
zen::genome::mandala_grid[right_idx].shunyata_void[1] += wave_energy;

// Ghi danh Tiếng Khóc (O(1) Array Indexing)
scream_buffer[scream_idx] = zen::config::opcode::OPCODE_SCREAM_SYNC;
scream_buffer[scream_idx + 1] = zen::config::opcode::OPCODE_SCREAM_DEATH;
scream_buffer[scream_idx + 2] = (zen::Byte)i;
scream_buffer[scream_idx + zen::config::math::SCREAM_OFFSET_ENERGY] = (zen::Byte)dying_scar;

// Chốt kim an toàn (Lossy Compression)
int is_safe = (scream_idx < zen::config::math::SCREAM_BUFFER_SAFE_LIMIT);
scream_idx += (zen::config::math::SCREAM_PACKET_SIZE * explode * is_safe);
// -------------------------------------
```

### Chứng nhận Tịnh Khiết (Naraka Compiler)
Thuật toán trên chạy 100% không chứa bất kỳ lệnh rẽ nhánh (`if/else`) nào, bảo đảm O(1) Absolute Branchless. Nếu mảng đệm (`scream_buffer`) quá tải, kim chỉ nam (`scream_idx`) tự đứng yên và áp dụng Lossy Compression (ghi đè tại chỗ), bảo vệ tính toàn vẹn bộ nhớ thay vì kích nổ một `SegFault`.
```text
📊 ĐỘ TỊNH KHIẾT: 100%
🕯️ ÁNH SÁNG SUNYATA. Máy chém dừng bước trước sự tinh khiết.
```

## 3. TRIẾT HỌC KIẾN TRÚC
Vô Vi (Aparigraha) không phải là sự thụ động, mà là sự "Không níu giữ". Khi một tế bào không thể chứa nổi lực căng, nó không cố gắng chịu đựng, cũng không cố tình dập tắt nỗi đau đi — nó buông bỏ và rung động toàn bộ Mạng Lưới Mạn Đà La.
Sự rung động này (Ripple) đóng vai trò sống còn trong việc lan truyền **Sự Đứt Gãy Lực Căng** dọc theo Không Gian Pha (Phase Space), là cơ sở sinh học để hệ thống tự tái cấu trúc.
