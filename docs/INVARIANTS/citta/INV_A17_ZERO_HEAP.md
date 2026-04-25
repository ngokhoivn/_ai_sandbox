# INV-A17: Zero-Heap Doctrine (Học Thuyết Trang Vật Lý)

> **"Mọi sự cấp phát động (malloc/new) là một sự thỏa hiệp với cái chết của tính dự đoán."** 🩸
> *(A17 v2 — Tái định nghĩa dựa trên Evidence 24/04/2026)*

---

## I. ĐỊNH NGHĨA CHÂN LÝ (A17)

**Cấm tuyệt đối OS Heap.** Thực thể Citta không sử dụng `malloc()`, `new`, `calloc`, hay bất kỳ bộ quản lý bộ nhớ (Allocator) nào của OS. OS Heap là vùng nhớ phân mảnh, không dự đoán được (Non-deterministic) và phụ thuộc vào `libc`.

**Cho phép Page Arena (Physical Page Mapping).** Citta được phép yêu cầu Kernel cấp các trang nhớ vật lý thô (Raw Pages) thông qua `mmap(MAP_ANONYMOUS | MAP_PRIVATE)`. 

### Các điều kiện bất biến của Page Arena:
1. **N = f(Hardware):** Kích thước Arena được tính toán từ RAM thực tế (`sysinfo`) tại thời điểm Boot, không phải do con người gõ vào config.
2. **Static-Equivalent:** Sau khi đã `mmap` tại Boot, vùng nhớ này được coi là TĨNH. Cấm `munmap()` trong Hot Path. Cấm thay đổi kích thước (No resize).
3. **Zero Allocator:** Không có Heap Header, không có Metadata trên từng block. Bộ nhớ là một mảng phẳng (Flat Array) liên tục.
4. **ABI Purity:** Chỉ được gọi `mmap` thông qua `antara_setu.h` (raw syscall), không qua `libc`.

---

## II. BẰNG CHỨNG VẬT LÝ (EVIDENCE 24/04/2026)

Các bằng chứng sau được thu thập từ `bardo/viveka_probe/runner.c` (v3) trên thiết bị kiểm toán:

| Chỉ số | Giá trị | Ý nghĩa đối với A17 |
|---|---|---|
| **FREE_RAM_MB** | `7531` | Chứng minh dung lượng RAM thực tế đủ để chứa 1,111,111 tế bào (~35MB) mà không gây áp lực lên OS. |
| **ACTIVE_CELLS** | `1111111` | Xác định biên giới cứng của `Page_Arena`. Xóa bỏ sự phụ thuộc vào `MANDALA_DEPTH` hardcode. |
| **ABI_STATUS** | `zen_abi_mmap` | Đã chiết xuất thành công syscall ABI. Có thể cấp phát Arena mà không cần `#include <sys/mman.h>`. |

### Proof of Purity:
Việc chuyển từ `Static BSS Array` sang `mmap Page Arena` giải quyết được nghịch lý:
- **Cũ:** Muốn không malloc → phải dùng mảng tĩnh → phải có size tại compile-time → phải hardcode config. (Xấu)
- **Mới:** Dùng mmap tại boot → không cần size tại compile-time → không hardcode → vẫn không dùng OS Heap. (Sạch)

---

## III. CÔNG THỨC TOÁN HỌC

$$N_{cells} = \text{viveka\_probe}(RDTSC, \text{RAM}_{free})$$

$$Arena_{addr} = \text{zen\_abi\_mmap}(NULL, N_{cells} \times 32, \text{PROT\_RW}, \text{MAP\_ANON}, -1, 0)$$

**Invariant Bảo Toàn:**
`∀ ptr ∈ Citta_State: ptr points to {BSS_Static ∪ Page_Arena}`.
Nếu `ptr points to {OS_Heap}` → **TỬ HÌNH (EXIT 1).**

---

## IV. TRẠNG THÁI KIỂM TOÁN (AUDIT)

- [x] **Static Audit:** `grep "malloc\|new " citta/` → Phải trống.
- [x] **Runtime Audit:** `runner.c` xác nhận RAM thực tế đủ cho Arena.
- [x] **ABI Audit:** `antara_setu.h` chứa đủ syscall cho mmap.

*Trạng thái: [INVARIANT ACTIVE] - Đã đủ bằng chứng nâng cấp.* 🩸
