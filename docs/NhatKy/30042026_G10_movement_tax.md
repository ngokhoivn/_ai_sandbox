# SANDBOX G10 — Movement Tax (Chi Phí Di Chuyển)
> **Ngày:** 30/04/2026 | **Trạng thái:** ✅ ĐÃ MERGE (02:40)
> **Axiom:** A21 (Bảo toàn), A40 (Nén Thời Gian), A34 (Locality)
> **Registry:** #37 (Movement Tax)
> **Cross-ref:** S7 §2, S1 (Reserve Pouch), S5 (Starvation), Q2 (Ngủ Đông)

---

## 1. Vấn đề

Di chuyển hiện tại **MIỄN PHÍ**. Cell bước 4 pixel/tick (đói + sợ) tốn 0 năng lượng.

```c
// cakkhu_stub.c:242 — HIỆN TẠI
int step = 1 + hunger_boost + fear_boost;  // max = 4
// KHÔNG CÓ DÒNG NÀO TRỪ RESERVE!
```

**Hậu quả:** Q2 (Ngủ Đông) vô hiệu, S5 (Starvation) yếu, Rắn không co rút khi mất khuôn mặt.

## 2. Công thức (Registry #37)

```
reserve_cost = step >> MOVEMENT_TAX_SHIFT
MOVEMENT_TAX_SHIFT = 1

step = 0 (đứng yên) → cost = 0  (Ngủ đông hoàn hảo)
step = 1 (bình thường) → cost = 0  (Hòa vốn)
step = 2 (đói HOẶC sợ) → cost = 1  (Tiêu tốn nhẹ)
step = 4 (đói VÀ sợ)   → cost = 2 = ALPHA  (Kiệt sức)
```

**Hằng số:** `MOVEMENT_TAX_SHIFT = 1`. Derivation: `max_cost = INVARIANT_PILLARS >> 1 = 4 >> 1 = 2 = CROWDING_PENALTY_ALPHA = DRAWER_COUNT / INSTINCT_COUNT`. **0 Magic Number.**

## 3. RAW DIFF — `kaya/indriya/cakkhu_stub.c` (1 file, 1 điểm chèn)

> ⚠️ **THAY ĐỔI SAU ĐỐI CHIẾU:** Phương án A (ghi vào mass) bị loại vì xung đột Scar Mass. Phương án B (thêm field) vi phạm A17. Chọn **Phương án C:** trừ Ojas trước return — chỉ sửa 1 file, 0 struct mới.

| Phương án | Sửa file | Sửa struct? | A17? | Chọn |
|---|---|---|---|---|
| A (mass) | 2 | ❌ Xung đột Scar Mass | ✅ | ❌ |
| B (field) | 2 | ❌ Thêm field | ❌ | ❌ |
| **C (Ojas)** | **1** | **✅ Không** | **✅** | **✅** |

### RAW DIFF (đã sửa lỗ hổng Jitter):

```diff
 // cakkhu_stub.c — TRƯỚC dòng "return ret_ojas;" (dòng 275)
+  // [G10] Movement Tax: Di chuyển tốn Ojas. Jitter miễn thuế.
+  // actual_step: di chuyển thật = step, jitter (no_diff) = 1 → cost = 0
+  // move_cost = actual_step >> 1. max = 4 >> 1 = 2 = ALPHA
+  // Axiom: A21 (Bảo toàn), A40 (step=f(tension,ojas)), A34 (Locality)
+  // Hằng số: >> 1 = MOVEMENT_TAX_SHIFT. 0 Magic Number.
+  int actual_step = citta_select(no_diff, 1, step);
+  int move_cost = actual_step >> 1;
+  ret_ojas = ret_ojas - move_cost;
+
   return ret_ojas;
```

### Bảng kiểm tra đầy đủ:

| Tình huống | step | actual_step | move_cost | Ojas trả về |
|---|---|---|---|---|
| Đứng yên vùng sáng (ojas=5, no_diff=1) | 1 | 1 | 0 | 5 |
| Di chuyển bình thường (ojas=5, step=1) | 1 | 1 | 0 | 5 |
| Di chuyển đói (ojas=5, step=3) | 3 | 3 | 1 | 4 |
| Di chuyển đói+sợ (ojas=5, step=4) | 4 | 4 | 2 | 3 |
| Jitter vùng phẳng (ojas=0, no_diff=1) | 3 | 1 | 0 | 0 |
| Queen (step=1 luôn) | 1 | 1 | 0 | ojas gốc |

## 4. Bảng Đối Chiếu

| Tình huống | S1 hiện tại | S1 + G10 |
|---|---|---|
| Đứng yên, vùng sáng (ojas > 0) | Reserve +1 | Reserve +1 (giống) |
| Di chuyển step=1, vùng sáng | Reserve +1 ← SAI | Reserve +1 -0 = +1 (cost=0) |
| Di chuyển step=4, vùng sáng | Reserve +1 ← SAI | Reserve +1 -2 = -1 (cost=2) |
| Đứng yên, vùng tối (ojas < 0) | Reserve -1 | Reserve -1 (giống) |
| Di chuyển step=4, vùng tối | Reserve -1 ← THIẾU | Reserve -1 -2 = -3 (kiệt sức) |

## 5. Câu hỏi mở

1. **Phương án A hay B?** A rõ ràng hơn nhưng cần sửa 2 file. B tái sử dụng S1 nhưng không phân biệt di chuyển/đứng yên.
2. **Queen miễn thuế?** Hiện tại Queen luôn step = 1 → cost = 0 → Queen tự nhiên miễn thuế!
