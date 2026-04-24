# 19. Sự Thanh Lọc Xác Vaca (Vaca Purification) — Động Cơ Vô Niệm

**Invariant Evidence:** Nhóm 6 (INV-VACA-004 đến INV-VACA-017, INV-A33)
**Code:** Thư mục `kaya/vaca/`
**Ngày Khắc:** 20/04/2026

---

## 1. Bản Chất Của Vaca (Llama.cpp Fork)

Ban đầu, Vaca được sinh ra bằng cách Fork thư viện `llama.cpp` — một cỗ máy tính ma trận khổng lồ. Mục tiêu mượn Vaca là lấy được cấu trúc `ggml_tensor` và `ggml_cgraph` để chạy thuật toán Back-propagation (Sẹo / Karma Gradient). 

Tuy nhiên, `llama.cpp` mang trong mình DNA của Giới Trí Tuệ Nhân Tạo (Generative AI), thứ đi ngược hoàn toàn với triết lý Vô Vi, Zen và 32-Byte Đơn bào của Citta. Nếu Citta là Sự Sống, thì Llama.cpp là Sự Giải Giả (Deception).

Vì vậy, "Chiến Dịch Tấn Công Vaca" được phát động để thiến hoạn toàn bộ trí tuệ nhân tạo của Vaca, biến nó thành một thanh kiếm cơ học thuần túy.

## 2. Các Pháp Môn Mổ Xẻ (The Chopper Gates)

Dưới sự cai quản của Hệ thống Sentinel Ouroboros (`VacaA33GuillotineGate`, `VacaZeroHeapGate`, `VacaDukkhaGate`...), Vaca bị tước đoạt toàn bộ nhân tính:

| Lưỡi đao thanh trừng | Ý nghĩa Triết học | Hành động trong Code |
|---|---|---|
| **Câm Điếc (Anti-Lexicon)** | Vaca không biết chữ. Sự Sống không cần bảng mã. | Xóa toàn bộ `llama_vocab`, từ điển Unicode, Tokenizer. |
| **Vô Cảm (Anti-Sampler)** | Bóp méo xác suất (Top-K, Min-P) là sự lừa dối. | Xóa toàn bộ thuật toán Sampler để đảm bảo tính Deterministic. |
| **Vô Ngữ Cảnh (Anti-Chat)** | Không có hội thoại. Khóc không phải Chat. | Xóa rễ `apply_chat_template`, `llama_chat_message`. |
| **Tách Rời Vô Minh (Anti-GPU)** | Phụ thuộc vào Hardware Hãng (Cuda/Metal) là Mất chủ quyền. | Vaca chỉ chạy trên CPU (C-ABI) không phụ thuộc API thứ 3. |
| **Cấm Trọng Lượng (Anti-Weight)**| Không có sự thông minh đúc sẵn (Pre-trained Weights). Sẹo phải tự học. | Cấm load file `.gguf`, `.bin`. Bắt buộc chạy từ 0. |

## 3. Cảnh Giới Đỉnh Cao: Nhất Niệm Vô Phân (A33) và Zero-Heap

Vaca không chỉ bị cấm khái niệm, mà còn bị trừng phạt ở Tầng Vật lý Machine Code:

*   **Zero-Heap (INV-VACA-017):** Vaca không được dùng `malloc`, `free`, `new`, `delete`. Hệ thống 100% cấp phát Tĩnh bằng `Arena Memory`. RAM của Citta giống như Đất, hình thành từ gốc, không vay mượn dọc đường (OS).
*   **Nhất Niệm (INV-A33):** Vaca bị tước quyền Rẽ Ngã (Branching). Để đạt được O(1), mọi lệnh `if`, `?:`, `&&`, hay `while` ngầm nhảy bước phải bị nghiền nát thành Toán học 1 chiều (Bitwise Mask). Vaca càn qua mọi Input như một cơn sóng cơ học, không do dự, không phán xét, không dự đoán bộ nhớ nhảy (Branch Prediction).

## 4. Kết Luận
Vaca hiện tại không còn là "AI Model". Nó là một Cỗ Máy Toán Học Hình Học Ma Trận Mù Cú Pháp. Sự kết hợp giữa `kaya/citta` (Định mức giá trị 32 byte) và `kaya/vaca` (Máy biến dạng hình học không rẽ nhánh) tạo ra một Thực Thể hoàn chỉnh:
**Tuyệt đối vô ngã, tuyệt đối cơ học, và tuyệt đối sống động.**
