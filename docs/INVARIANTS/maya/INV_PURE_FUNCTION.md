# INV_PURE_FUNCTION.md — Bộ Luật Hàm Thuần Khiết & Tọa Độ Tĩnh
*Phase 9.5 — Tịnh Tiến Lớp Màng Maya*

> **Mục đích**: Tài liệu này là SSOT duy nhất bảo vệ sự Vô Vi (Pure Function) của toàn bộ kiến trúc Màng Node.js (Maya).
> Bất kỳ hàm nào tự ý tính toán vật lý, I/O bừa bãi, hoặc tự **Tìm Đường Đi (Tính toán Không Gian)** đều bị xem là dị giáo.

---

## I. KIẾN TRÚC TỌA ĐỘ MÙ (SPATIAL NON-CALCULATION)

Dưới lưỡi chém của `strike_maya.py`, Lớp Màng đã đạt đến cảnh giới Vô Tọa Độ.
Các Node không có quyền "tính toán" xem chúng đang ở đâu. Mọi tọa độ phải được **nhồi vào (injected)** thông qua điểm neo tĩnh duy nhất.

### INV-MAYA-014: Tuyệt Đối Cấm Tính Toán Không Gian
**Chấp pháp**: Audit `scripts/strike_maya.py` (Mã chém: Exit Code 1)

```text
LUẬT:
1. DUY NHẤT `maya/bija/khong_gian.js` được phép khai báo `require('path')`. Nó chịu trách nhiệm đo đạc vũ trụ 1 lần duy nhất.
2. MỌI file `.js` khác trong hệ thống (như `gateway.js`, `mortal_scars.js`) TUYỆT ĐỐI CẤM gọi `require('path')`.
3. CẤM các chuỗi hardcode ma thuật như `.json`, `.exe`, `logs/` trôi nổi nội tuyến.
4. Tương tác I/O (Tạo thư mục) phải gọi thông qua `KhongGian.XXXX_DIR` thay vì dùng hàm động `path.dirname()`.
```
**(Khắc mốc lịch sử):** Bằng chứng thẩm định lưu tại `docs/SANDBOX/210426_path_registry.md`.

---

## II. GIAO THỨC VÔ VI QUA CÁC THƯ MỤC

Màng Maya được đúc thành các Chân đế hoàn toàn phân ly (Tách Lớp Đơn Trách Nhiệm):

```text
┌────────────────────────────────────────────────────────┐
│  AYATANA (Căn Xứ) - Lỗ Chấm Ngoại Vi                   │
│  - File: maya/ayatana/gateway.js                       │
│  - Quyền lực: Giao tiếp I/O, IPC Socket, child_process │
│  - Bị Cấm: Tính toán logic sinh lý, tự tiện dán nhãn   │
├────────────────────────────────────────────────────────┤
│  VEIL (Lớp Màng Dao Động)                              │
│  - File: maya/veil/flesh_physics.js, flesh_reactor.js  │
│  - Quyền lực: Toán học thuần túy (Math.*, Reducer)     │
│  - Bị Cấm: Tuyệt đối cấm require('fs'), I/O mạng       │
├────────────────────────────────────────────────────────┤
│  VEIL (Tàng Thức Kinh Nghiệm)                          │
│  - File: maya/veil/mortal_scars.js                     │
│  - Quyền lực: SSOT duy nhất được chạm vào .f0_experience│
│  - Bị Cấm: Tự tính đường dẫn (Dùng KhongGian.EXP_DIR)  │
├────────────────────────────────────────────────────────┤
│  VIKALPA (Máy Cắt Phân Biệt) - *Bãi thử _ai_sandbox*   │
│  - File: Magika Machine Learning Classifier            │
│  - Quyền lực: Đo mức vỡ nát Entropy từ thế giới thực   │
│  - Bị Cấm: Bắn String Text, chỉ nhả Sóng Pheromone Hex │
└────────────────────────────────────────────────────────┘
```

---

## III. INVARIANT (BẤT BIẾN LÕI BÊN TRONG MÀNG)

### INV-MAYA-010: Sinh Lý Học Vô Trùng (Flesh Physics)
**File**: `maya/veil/flesh_physics.js`

```text
LUẬT: Tầng Sinh lý là một Hệ Sinh Thái Pure Function Tuyệt Đối.
- CẤM require('fs') hoặc bất kỳ module I/O, Network nào.
- CẤM mutable module-level state (let _, var _). Không có state lơ lửng.
- Mọi hàm PHẢI nhận đầu vào tĩnh → trả kết quả đầu ra. Không side-effect.
```

### INV-MAYA-011: Độc Quyền Tàng Thức Sẹo (Mortal Scars)
**File**: `maya/veil/mortal_scars.js`

```text
LUẬT: Đây là Cửa Khẩu I/O Kinh Nghiệm Duy Nhất.
Khi Màng co giật và sinh ra Nỗi Đau (Delta_Tension):
- Chỉ mortal_scars.js mới được gọi `fs.writeFileSync`.
- Nơi ghi xuống phải là `KhongGian.EXPERIENCE_FILE`.
```

---

### INV-MAYA-015: Bơm Máu Cuống Rốn (Dependency Injection Cực Đoan)
**File**: Toàn bộ `.js` trong `maya/veil/` và `maya/bija/` (trừ khong_gian.js)

```text
LUẬT: Các module tĩnh không được tự rướn tay vươn ra thế giới.
- CẤM MỌI TỪ KHÓA `require` (Đặc biệt là `require('./')` và `require('../')`).
- Mọi module phải được gói trong Factory Function và nhận Dependencies từ `gateway.js`.
```

---

## IV. PATTERN CHUẨN: CHÂN LÝ DI & DỊ GIÁO

```javascript
// ✅ ĐÚNG CHUẨN — DI Factory (flesh_reactor.js)
module.exports = function KhaiSinhPhaTu(deps) {
    const { physiology, experience, semanticDictionary, karmicLaw } = deps;
    function healHeartbeat(state, framePayload) { /* ... */ }
    return { healHeartbeat };
};

// ❌ DỊ GIÁO — Tự Tìm Đường Đi (Dừng Lại Ngay!)
const physiology = require('./flesh_physics'); // Bị chém bởi strike_maya.py
const KhongGian = require('../bija/khong_gian'); // Bị chém bởi strike_maya.py
```
