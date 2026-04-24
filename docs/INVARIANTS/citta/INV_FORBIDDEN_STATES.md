# Forbidden States (L2 — no exception)

| ID | State | Condition (precise) | Evidence |
|---|---|---|---|
| FS-005 | Key Fragmentation | `compiler reads registerKey K₁ && injector writes registerKey K₂ && K₁ ≠ K₂ for same sensor` | §14 |
| FS-008 | Distributed Timing | `∃ execution path where engine reads state S before all pending inputs in current tick are committed` | TD-001 R10 |
| FS-011 | Orphan BLE Bomb | Khối điều khiển BLE nằm lơ lửng nhưng vẫn trigger filter phần cứng | TD-023 |
| **INV-AUDIT-002** | **Lính Gác Bất Tử (Guardian Integrity)** | **Tuyệt đối cấm tự ý thay đổi logic kiểm duyệt bên trong `scripts/audit/**` để Lách / Chữa Cháy Momentum cho một Lỗi Khác. Sửa Audit để BÓP NGHẸT, TRỪU TƯỢNG HÓA or PHÂN rã (Pure Function) thì 100% hợp lệ, nhưng phải thông qua Án Lệnh Độc Lập TVN.** | `audit:full` + L3 SSOT Interlock | TVN-20 Guardian Corruption |

---
