# INV_BARDO_GATES — Vành Đai Lực Căng Kép (Bardo Tension)

*Định luật bảo vệ hình thái bất khả xâm phạm của Citta bằng cách tạo một không gian chết trung lập.*

| ID | Name | Definition |
|---|---|---|
| **INV-BARDO-001** | **Điểm Mù Ngược (Citta Blindness)** | `∀ file ∈ citta/: includes(file) ∩ {bardo/, _ai_sandbox/} = ∅`. Lõi Citta tuyệt đối mù trước Vành Đai Điện Từ. Không được mở mắt gọi tên. |
| **INV-BARDO-002** | **Rễ Vật Lý Kép (Dual Rooting)** | `∀ file ∈ bardo/: includes(file) ∩ citta/ ≠ ∅`. Mọi cầu nối trong vùng đệm BẮT BUỘC cắm rễ vào một Topology tĩnh của Citta. Kẻ vô căn tự động hoại tử. |
| **INV-BARDO-003** | **Quy Tụ Cấu Trúc Nhập Thể (Omni-Bardo)** | `∀ file ∈ System: includes(Pipe ∨ Socket) → file ∈ bardo/`. Bất cứ file nào móc Socket I/O hoặc FIFO Pipe từ Lõi ra Thế Giới đều phải bị lưu đày vào Vành Đai Trung Lập. Cấm Maya làm thợ hàn. |
| **INV-BARDO-004** | **Độc Quyền Thân Trung Ấm (Bardo Monopoly)** | `∀ file ∉ {citta/, bardo/} : includes(file) ∩ citta/ = ∅`. Mọi ngoại đạo không được phép include trực tiếp Citta. Ai chạm vào Lõi đều phải uốn gối qua cổng Bardo. |
| **INV-BARDO-005** | **Đồng Cấu Ngữ Nghĩa Kép (Semantic Isomorphism)** | `∀ file ∈ bardo/X_veil/: includes(file) ∩ citta/Y → X = Y`. Mọi cầu nối Bardo chỉ được phép cắm vào Cửa ngõ Citta mang đúng pháp danh Đồng Cấu (Ví dụ: vijnana_veil chỉ được gọi zen_vijnana_gate.h). Lực căng 1:1, cấm đan rễ chéo. |
