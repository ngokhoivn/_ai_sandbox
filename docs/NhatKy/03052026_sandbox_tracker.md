# [BÃI THỬ] LỚP MÀNG MAYA — BỘ THEO DÕI MỤC TIÊU ONE-SHOT (ONE-SHOT TRACKER)

> **Mục tiêu:** Áp dụng ý tưởng "Lấy chu vi + đường chéo" của Người Đào Kênh để khóa mục tiêu động.
> **Quy tắc Kiến trúc:** 
> - TUYỆT ĐỐI CẤM Đệ quy (Recursion) ở Lõi. Dùng Vòng lặp `requestAnimationFrame` ở Trình duyệt (Maya).
> - Mắt (Cakkhu) không lưu Ký ức. Ký ức (memory_diag, memory_hsv) được lưu trên RAM của Trình duyệt Web (TypeScript).
> - WebApp làm nhiệm vụ "Bơm Ojas" nếu tìm thấy vật thể khớp Ký ức.
> - CẤM `as any`. Mọi hàm phải có Type Annotation rõ ràng.

> **PHIÊN BẢN 2 — ĐÃ SỬA 4 LỖ HỔNG:**
> 1. ~~Thiếu Type Annotation~~ → Đã thêm Interface + Type cho tất cả hàm
> 2. ~~Chia cho 0 khi Lock lỗi~~ → Đã thêm Guard `MIN_DIAG_THRESHOLD`
> 3. ~~Ký ức trôi dạt (Drift)~~ → Đã giữ nguyên `origin_diag` bất biến, chỉ dùng nó để so sánh
> 4. ~~Blob rỗng (Ghost Target)~~ → Đã thêm Guard kiểm tra diện tích Blob tối thiểu

```typescript
// =========================================================================
// MÃ NGUỒN THỰC (TYPESCRIPT) — CHẠY TRÊN TRÌNH DUYỆT (WEBAPP)
// Kết nối trực tiếp với file WASM của Lõi Citta
// CẤM: as any
// =========================================================================

// ── Kiểu dữ liệu Cứng (Type Annotation) ──
interface HSVRange {
    min: [number, number, number]; // [H_min, S_min, V_min]
    max: [number, number, number]; // [H_max, S_max, V_max]
}

interface BoundingBox {
    left: number;
    right: number;
    top: number;
    bottom: number;
}

interface BlobResult {
    min_x: number;
    max_x: number;
    min_y: number;
    max_y: number;
}

interface WasmExports {
    citta_hsv_inRange: (
        min_H: number, min_S: number, min_V: number,
        max_H: number, max_S: number, max_V: number
    ) => void;
    citta_extract_blob_o1: () => BlobResult;
}

// ── Hằng số Bảo vệ ──
const MIN_DIAG_THRESHOLD = 10;   // Đường chéo tối thiểu (pixel) để Lock hợp lệ
const MIN_BLOB_AREA      = 25;   // Diện tích tối thiểu (pixel²) để coi là vật thể thật
const MATCH_TOLERANCE    = 0.20; // Sai số đường chéo cho phép (20%)

// ── Khai báo bên ngoài (Giả lập API Trình duyệt & WASM) ──
declare function captureWebcamFrame(): { data: Uint8Array };
declare function extractAverageHSV(pixels: Uint8Array, box: BoundingBox): HSVRange;
declare function sendBluetoothCommandToRobot(x: number, y: number): void;
declare const wasmMemory: Uint8Array;
declare const wasm: WasmExports;

// ── 1. Ký ức của Màng (Bào tương của Trình duyệt) ──
let target_locked: boolean = false;
let memory_hsv: HSVRange = { min: [0,0,0], max: [0,0,0] };
let origin_diag: number = 0;  // [FIX #3] Đường chéo GỐC — BẤT BIẾN sau khi Lock

/**
 * HÀM KHÓA MỤC TIÊU (ONE-SHOT LEARNING)
 * Kích hoạt khi Người dùng đưa vật mẫu ra trước Camera và bấm "Lock"
 */
function lockTarget(pixels: Uint8Array, bounding_box: BoundingBox): boolean {
    const w: number = bounding_box.right - bounding_box.left;
    const h: number = bounding_box.bottom - bounding_box.top;
    const diag: number = Math.sqrt(w * w + h * h);
    
    // [FIX #2] Guard: Từ chối Lock nếu đường chéo quá nhỏ (Camera bị che / Lỗi)
    if (diag < MIN_DIAG_THRESHOLD) {
        console.warn("⛔ Lock thất bại! Đường chéo quá nhỏ:", diag);
        return false;
    }
    
    // Ghi nhớ Dải màu HSV trung bình của vật mẫu
    memory_hsv = extractAverageHSV(pixels, bounding_box);
    
    // [FIX #3] Ghi nhớ Đường chéo GỐC — Không bao giờ bị ghi đè lại
    origin_diag = diag;
    
    target_locked = true;
    console.log("✅ Đã khóa mục tiêu! Đường chéo gốc:", origin_diag);
    return true;
}

/**
 * VÒNG LẶP SĂN MỒI (TRACKING LOOP)
 * Cấm Đệ Quy! Dùng requestAnimationFrame để lướt trên Trục Thời Gian.
 */
function trackingLoop(): void {
    if (!target_locked) {
        requestAnimationFrame(trackingLoop);
        return;
    }

    // 1. Nhai khung hình Camera hiện tại
    const frame: { data: Uint8Array } = captureWebcamFrame();
    
    // 2. Chép khung hình vào Shared Memory của Lõi WASM (Zero-Copy)
    wasmMemory.set(frame.data);
    
    // 3. Gọi Kỳ Quan 14 (C++ WASM) để ép phẳng Màu sắc thành Mảng Nhị Phân Ojas
    wasm.citta_hsv_inRange(
        memory_hsv.min[0], memory_hsv.min[1], memory_hsv.min[2],
        memory_hsv.max[0], memory_hsv.max[1], memory_hsv.max[2]
    );
    
    // 4. Gọi Kỳ Quan (C++ WASM) để cắt Blob, tìm khối to nhất
    const blob: BlobResult = wasm.citta_extract_blob_o1();
    
    const current_w: number = blob.max_x - blob.min_x;
    const current_h: number = blob.max_y - blob.min_y;
    const current_area: number = current_w * current_h;
    const current_diag: number = Math.sqrt(current_w * current_w + current_h * current_h);
    
    // [FIX #4] Guard: Bỏ qua Blob ma (Ghost) nếu diện tích quá nhỏ
    if (current_area < MIN_BLOB_AREA) {
        requestAnimationFrame(trackingLoop);
        return;
    }
    
    // 5. THẨM ĐỊNH KÝ ỨC (MATCHING)
    // [FIX #3] So sánh với Đường chéo GỐC (origin_diag) — không bao giờ bị Drift
    const diag_diff: number = Math.abs(current_diag - origin_diag);
    const tolerance: number = origin_diag * MATCH_TOLERANCE;
    
    if (diag_diff < tolerance) {
         
         // MỤC TIÊU XÁC NHẬN! 
         const center_x: number = (blob.min_x + blob.max_x) / 2;
         const center_y: number = (blob.min_y + blob.max_y) / 2;
         
         // Trình duyệt (Maya) bắt đầu ném Ojas và kích thích Dây Thần Kinh
         // Gửi tọa độ qua Web Bluetooth cho con chip ESP32 (Nhục Thể) cắn lấy vật!
         sendBluetoothCommandToRobot(center_x, center_y);
    }

    // Tiến lên Tương lai (Lướt sóng thời gian O(1))
    requestAnimationFrame(trackingLoop);
}

// Bắt đầu vòng luân hồi
requestAnimationFrame(trackingLoop);
```
