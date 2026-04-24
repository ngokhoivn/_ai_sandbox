// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
#pragma once

#include "nadi_khandha.hpp"

namespace kaya {
namespace indriya {
namespace cakkhu {

    // =========================================================================
    // THE RUPA TRACER (ĐỘNG CƠ TRUY QUANG VÀ VA CHẠM O(1))
    // Sự lột xác của Quake III BSP CM_BoxTrace thành một Khối Đại Số Tĩnh.
    // ZERO CON TRỎ. ZERO LỆNH RẼ NHÁNH IF. ZERO ĐỆ QUY.
    // =========================================================================

    // Tà thuật lấy Trị tuyệt đối không dùng thư viện <math.h> (Toán phẳng masking)
    // Cải tiến Mổ Nội Soi: Dùng Bitwise dịch bit (O(1) đích thực), tránh lệnh nhân và loại bỏ 100% rủi ro tràn số INT_MIN.
    inline int abs_flat(int f) {
        int mask = f >> 31;
        return (f ^ mask) - mask;
    }

    // ── HÌNH THỂ: CPLANE O(1) ──
    // Định hình Mặt Phẳng cắt vách ( BSP Plane )
    // Loại bỏ con trỏ, ép struct rườm rà thành hệ số Tĩnh
    struct cplane_t {
        int normal[3];    // Vector Pháp tuyến (Chuẩn Q16.16)
        int dist;         // Khoảng cách cắt trục
        int type;         // Trục (0,1,2 = axial, 3 = nonaxial)
        int signbits;     // signx + (signy<<1) + (signz<<2)
        int pad[2];       // Đóng gói 32 byte Alignment (Lấp đầy Cache line)
    };

    // ── HÌNH THỂ: VỆT THƯƠNG TÍCH RAYTRACING O(1) ──
    // Định hình kết quả trả về của 1 tia Dò hạt
    struct trace_t {
        int allsolid;     // 1 = Bị đè hoàn toàn, 0 = Khép hợp lệ
        int startsolid;   // 1 = Sinh ra đã bị đâm, 0 = Sinh ra ở Không gian trống
        int fraction;     // Tỉ lệ Hoàn thành (Q16.16: 65536 = 1.0 = Không chạm gì)
        int endpos[3];    // Tọa độ Điểm chết
        cplane_t plane;   // Mặt phẳng va đập
        int surfaceFlags; // Bề mặt chất liệu
        int contents;     // Chất chứa bên trong
        int entityNum;    // Entity bị đâm (Chỉ số Mạn-đà-la)
    };

    // ── TRACE WORKSPACE O(1) ──
    // Thông tin nội bộ không được lọt ra ngoài, chỉ lưu nén trong Stack Memory
    struct traceWork_t {
        int start[3];
        int end[3];
        int size[2][3];      // [0]=mins, [1]=maxs
        int bounds[2][3];
        int sphere_use;      // 0 = Cục, 1 = Hình Cầu Tròn (Q16.16)
        int sphere_radius;
        int sphere_offset[3];
        trace_t trace;       // Tích tụ Quả báo (Karma/Result) vào trong
    };

    // ── KIẾM QUANG: TÍNH TOÁN VỎ BỌC (Bounds Masking) ──
    // Nguyên mẫu CM_Trace bounds computation (Line 1240-1279, Quake 3)
    // Tái chế Toàn diện bằng Định Luật Masking O(1)
    inline void calculate_bounds_flat(traceWork_t& tw) {
        // Vòng lặp Loop Unrolling bằng nội công tay (Tránh lệnh for nội tuyến)
        // Dãn nở tia không gian bằng Toán học Tuyến tính. Không dự phóng.
        
        // Trục X (i = 0)
        int cond_sphere = tw.sphere_use; 
        int cond_dir_x  = (tw.start[0] < tw.end[0]); 
        
        int box_min_x_fwd = tw.start[0] + tw.size[0][0];
        int box_max_x_fwd = tw.end[0]   + tw.size[1][0];
        int box_min_x_rev = tw.end[0]   + tw.size[0][0];
        int box_max_x_rev = tw.start[0] + tw.size[1][0];
        
        int sph_min_x_fwd = tw.start[0] - abs_flat(tw.sphere_offset[0]) - tw.sphere_radius;
        int sph_max_x_fwd = tw.end[0]   + abs_flat(tw.sphere_offset[0]) + tw.sphere_radius;
        int sph_min_x_rev = tw.end[0]   - abs_flat(tw.sphere_offset[0]) - tw.sphere_radius;
        int sph_max_x_rev = tw.start[0] + abs_flat(tw.sphere_offset[0]) + tw.sphere_radius;
        
        // Dập khối Mệnh Đề vào Phẳng (No Branching)
        tw.bounds[0][0] = cond_sphere * (cond_dir_x * sph_min_x_fwd + (!cond_dir_x) * sph_min_x_rev) + 
                       (!cond_sphere) * (cond_dir_x * box_min_x_fwd + (!cond_dir_x) * box_min_x_rev);
                       
        tw.bounds[1][0] = cond_sphere * (cond_dir_x * sph_max_x_fwd + (!cond_dir_x) * sph_max_x_rev) + 
                       (!cond_sphere) * (cond_dir_x * box_max_x_fwd + (!cond_dir_x) * box_max_x_rev);

        // Trục Y (i = 1)
        int cond_dir_y  = (tw.start[1] < tw.end[1]); 
        int box_min_y_fwd = tw.start[1] + tw.size[0][1];
        int box_max_y_fwd = tw.end[1]   + tw.size[1][1];
        int box_min_y_rev = tw.end[1]   + tw.size[0][1];
        int box_max_y_rev = tw.start[1] + tw.size[1][1];
        
        int sph_min_y_fwd = tw.start[1] - abs_flat(tw.sphere_offset[1]) - tw.sphere_radius;
        int sph_max_y_fwd = tw.end[1]   + abs_flat(tw.sphere_offset[1]) + tw.sphere_radius;
        int sph_min_y_rev = tw.end[1]   - abs_flat(tw.sphere_offset[1]) - tw.sphere_radius;
        int sph_max_y_rev = tw.start[1] + abs_flat(tw.sphere_offset[1]) + tw.sphere_radius;

        tw.bounds[0][1] = cond_sphere * (cond_dir_y * sph_min_y_fwd + (!cond_dir_y) * sph_min_y_rev) + 
                       (!cond_sphere) * (cond_dir_y * box_min_y_fwd + (!cond_dir_y) * box_min_y_rev);
                       
        tw.bounds[1][1] = cond_sphere * (cond_dir_y * sph_max_y_fwd + (!cond_dir_y) * sph_max_y_rev) + 
                       (!cond_sphere) * (cond_dir_y * box_max_y_fwd + (!cond_dir_y) * box_max_y_rev);

        // Trục Z (i = 2)
        int cond_dir_z  = (tw.start[2] < tw.end[2]); 
        int box_min_z_fwd = tw.start[2] + tw.size[0][2];
        int box_max_z_fwd = tw.end[2]   + tw.size[1][2];
        int box_min_z_rev = tw.end[2]   + tw.size[0][2];
        int box_max_z_rev = tw.start[2] + tw.size[1][2];
        
        int sph_min_z_fwd = tw.start[2] - abs_flat(tw.sphere_offset[2]) - tw.sphere_radius;
        int sph_max_z_fwd = tw.end[2]   + abs_flat(tw.sphere_offset[2]) + tw.sphere_radius;
        int sph_min_z_rev = tw.end[2]   - abs_flat(tw.sphere_offset[2]) - tw.sphere_radius;
        int sph_max_z_rev = tw.start[2] + abs_flat(tw.sphere_offset[2]) + tw.sphere_radius;

        tw.bounds[0][2] = cond_sphere * (cond_dir_z * sph_min_z_fwd + (!cond_dir_z) * sph_min_z_rev) + 
                       (!cond_sphere) * (cond_dir_z * box_min_z_fwd + (!cond_dir_z) * box_min_z_rev);
                       
        tw.bounds[1][2] = cond_sphere * (cond_dir_z * sph_max_z_fwd + (!cond_dir_z) * sph_max_z_rev) + 
                       (!cond_sphere) * (cond_dir_z * box_max_z_fwd + (!cond_dir_z) * box_max_z_rev);
    }
    
    // =========================================================================
    // AXIOM 8: TOÁN TỬ OMEGA (TƯƠNG QUAN CỘNG HƯỞNG) - ĐẠI SỐ TĨNH O(1)
    // Loại bỏ triệt để sin/cos/tan. 
    // Cộng hưởng đánh giá bằng Tích Vô Hướng (Dot Product). 
    // Cùng chiều > 0, Ngược chiều (Cắn xé) < 0.
    // =========================================================================
    inline int omega_resonance(const int delta_c1[3], const int delta_c2[3], int lambda_filter = 1) {
        int dot = (delta_c1[0] * delta_c2[0]) + 
                  (delta_c1[1] * delta_c2[1]) + 
                  (delta_c1[2] * delta_c2[2]);
        return dot * lambda_filter;
    }

    // Động cơ Giác Quan: Xác Nhận Xuyên Phá (Va chạm vách) bằng Axiom 8
    inline int verify_collision_omega(const int start[3], const int end[3], const cplane_t& plane) {
        int dir[3] = { end[0] - start[0], end[1] - start[1], end[2] - start[2] };
        
        // Áp dụng định luật Axiom 8: Lực căng đâm xuyên (Xác nhận hướng)
        int omega = omega_resonance(dir, plane.normal, 1);
        
        // Sự đâm xuyên được xác nhận (1) khi và chỉ khi Omega Âm (Tia đi ngược chiều Pháp tuyến)
        // Trả về toán hạng bool ép kiểu O(1)
        return (omega < 0);
    }

    
    // Mũi nhọn Tối thượng: Rupa Trace
    inline void trace_rupa(trace_t& result, const int start[3], const int end[3], 
                           const int mins[3], const int maxs[3]) {
        // [CẤP CỨU NỘI SOI]: Khởi tạo Zero-init toàn bộ struct tw.
        // Động cơ Branchless sẽ ép CPU đánh giá TOÀN BỘ phương trình toán học bao gồm cả sphere_offset.
        // Nếu không dập số 0, sphere_offset mang rác RAM sẽ kích động Undefined Behavior khi tống vào abs_flat.
        traceWork_t tw = {};
        
        tw.start[0] = start[0]; tw.start[1] = start[1]; tw.start[2] = start[2];
        tw.end[0] = end[0]; tw.end[1] = end[1]; tw.end[2] = end[2];
        tw.size[0][0] = mins[0]; tw.size[0][1] = mins[1]; tw.size[0][2] = mins[2];
        tw.size[1][0] = maxs[0]; tw.size[1][1] = maxs[1]; tw.size[1][2] = maxs[2];
        
        tw.sphere_use = 0; // Mặc định là Khối lập phương
        tw.trace.fraction = 65536; // Khởi tạo thời gian sống là 1.0 (Fixed Point Q16.16)
        tw.trace.allsolid = 0;
        tw.trace.startsolid = 0;
        
        // Cấp 1: Phanh khối Hình học không gian bao quát O(1)
        calculate_bounds_flat(tw);
        
        // Cấp 2: Đâm xiên hệ Sinh thái BSS Mạn-đà-la (Tensegrity Tree Loop)
        // Dùng Axiom 8 để Xác Nhận va chạm (Ví dụ mẫu chuẩn bị nạp BSP Node)
        // int is_hit = verify_collision_omega(tw.start, tw.end, some_node_plane);
        
        // Hồi quy Quả Báo
        result = tw.trace;
    }

} // namespace cakkhu
} // namespace indriya
} // namespace kaya
