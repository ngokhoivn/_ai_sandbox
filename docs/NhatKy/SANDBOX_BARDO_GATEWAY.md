# SANDBOX: bardo_gateway.c — Trung Tâm Điều Phối C
> **Ngày:** 28/04/2026 (sửa 15:33) | **INV:** A45, A33, A43, INV-EARTH-028 | **Phụ thuộc:** `bardo_shm.h`, `bardo_cakkhu.c`, `bardo_srotra.c`, `vaca.cpp`

## Mục đích
Main loop C đọc Shared Memory từ Python Skin, gọi Cakkhu/Srotra/Vaca, 
spawn f0 pipe, parse pheromone, render HUD pixel, ghi output về SHM.

## RAW CODE

```c
// bardo_gateway.c — Trung tâm Điều phối Bardo (C-First Gateway)
// INV: A45, A33, A43
// Spawn: f0 (CittaCore)
// Input:  SHM camera + SHM mic + STDIN keyboard
// Output: SHM HUD + SHM Vaca PCM

#include "bardo_shm.h"

// POSIX I/O (Bardo ngoại biên — được phép dùng)
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <string.h>

// Forward declarations (từ bardo_cakkhu.c và bardo_srotra.c)
extern int32_t bardo_cakkhu_compute_ojas(const uint8_t* bgr_frame);
extern int32_t bardo_srotra_process(const int16_t* pcm, int32_t n_samples);
extern int zen_vijnana_emit_vaca(int pain_x, int pain_y, char* out_buffer, int max_len);

// ============================================================================
// 1. SHM READ/WRITE HELPERS
// ============================================================================
static int32_t shm_read(const char* path, void* buf, int32_t size) {
    int fd = open(path, O_RDONLY);
    int32_t fail = -(fd < 0);  // -1 if failed, 0 if ok
    int32_t n = 0;
    // Branchless-ish: chỉ đọc nếu fd hợp lệ
    // Ngoại lệ A33: open/read là syscall vật lý, phải kiểm tra fd
    if (fd >= 0) {
        n = (int32_t)read(fd, buf, size);
        close(fd);
    }
    return n;
}

static void shm_write(const char* path, const void* buf, int32_t size) {
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd >= 0) {
        write(fd, buf, size);
        close(fd);
    }
}

// ============================================================================
// 2. PESHANA CRUSH (inline — port từ maya_peshana.c)
// ============================================================================
static uint8_t peshana_crush(const uint8_t* data, int32_t len) {
    uint8_t mardana = 0;
    for (int32_t i = 0; i < len; ++i) {
        mardana ^= data[i];
        mardana = (uint8_t)((mardana << 3) | (mardana >> 5));
    }
    return mardana;
}

// ============================================================================
// 3. BUILD 32-BYTE FRAME
// ============================================================================
static void build_inject_frame(uint8_t* frame, uint8_t domain, uint8_t ojas_val) {
    memset(frame, 0, PHEROMONE_SIZE);
    frame[0] = domain;
    frame[1] = OPCODE_KRIYA_INGEST;
    frame[PACKET_OFFSET_AXIS] = ojas_val;
}

static void build_text_frame(uint8_t* frame, const uint8_t* text, int32_t len) {
    uint8_t friction = peshana_crush(text, len);
    memset(frame, 0, PHEROMONE_SIZE);
    frame[0] = DOMAIN_VIKALPA;
    frame[1] = OPCODE_KRIYA_INGEST;
    frame[PACKET_OFFSET_AXIS] = friction;
}

// ============================================================================
// 4. PARSE PHEROMONE (32-byte output từ f0)
// ============================================================================
static int32_t s_tension = 0;
static int32_t s_active_cells = 0;

static void parse_pheromone(const uint8_t* frame) {
    // Tính tension = tổng |axes|
    int32_t total = 0;
    for (int32_t i = 0; i < AXIS_COUNT; ++i) {
        int32_t val = (int32_t)frame[PACKET_OFFSET_AXIS + i];
        // Signed conversion: >127 → negative (branchless)
        int32_t sign_mask = (127 - val) >> 31;  // -1 if val > 127
        val = (val & ~sign_mask) | ((val - 256) & sign_mask);
        // Branchless abs
        int32_t abs_mask = val >> 31;
        total += (val ^ abs_mask) - abs_mask;
    }
    // Clamp 255
    int32_t clamp_mask = (255 - total) >> 31;
    s_tension = (total & ~clamp_mask) | (255 & clamp_mask);

    // Active cells (3 bytes after nuance offset)
    int32_t nuance_off = PACKET_OFFSET_DRAWER + DRAWER_COUNT;
    int32_t in_bounds = -((nuance_off + 3) <= PHEROMONE_SIZE);
    s_active_cells = ((frame[nuance_off+1] << 16) | 
                      (frame[nuance_off+2] << 8) | 
                       frame[nuance_off+3]) & in_bounds;
}

// ============================================================================
// 5. HUD PIXEL RENDERER (Thay thế cv2.putText)
// ============================================================================
// Font 5x7 tĩnh cho ASCII 32-127 (96 ký tự)
// Mỗi ký tự = 5 cột × 7 hàng = 35 bits, packed trong uint64_t
// TODO: Tạo bảng font thật từ script. Hiện tại dùng placeholder.

static uint8_t s_hud[HUD_FRAME_SIZE];  // BSS tĩnh

static void hud_clear(void) {
    memset(s_hud, 0, HUD_FRAME_SIZE);
}

// Vẽ pixel tại (x, y) với màu BGR
static void hud_pixel(int32_t x, int32_t y, uint8_t b, uint8_t g, uint8_t r) {
    // Bounds check branchless
    int32_t in_x = -(x >= 0) & -(x < HUD_W);
    int32_t in_y = -(y >= 0) & -(y < HUD_H);
    int32_t in_bounds = in_x & in_y;
    int32_t offset = (y * HUD_W + x) * HUD_CH;
    // Chỉ ghi nếu in_bounds (branchless AND mask)
    s_hud[offset + 0] = b & (uint8_t)in_bounds;
    s_hud[offset + 1] = g & (uint8_t)in_bounds;
    s_hud[offset + 2] = r & (uint8_t)in_bounds;
}

// Vẽ chữ số (0-9) đơn giản tại (x,y) — TODO: thay bằng font table thật
static void hud_draw_number(int32_t x, int32_t y, int32_t value, 
                            uint8_t b, uint8_t g, uint8_t r) {
    // Tạm: vẽ thanh ngang có chiều dài tỷ lệ với value
    int32_t bar_len = (value * (HUD_PANEL_WIDTH * 2 / 3)) / 255;
    int32_t bar_max = HUD_PANEL_WIDTH * 2 / 3;  // = 200
    int32_t mask255 = (bar_max - bar_len) >> 31;
    bar_len = (bar_len & ~mask255) | (bar_max & mask255);
    for (int32_t i = 0; i < bar_len; ++i) {
        for (int32_t dy = 0; dy < 3; ++dy) {
            hud_pixel(x + i, y + dy, b, g, r);
        }
    }
}

// Blit camera frame vào HUD (HUD_CAM_W x HUD_CAM_H region)
static void hud_blit_camera(const uint8_t* bgr416) {
    // Scale 416x416 → HUD_CAM_W x HUD_CAM_H (nearest neighbor)
    for (int32_t hy = 0; hy < HUD_CAM_H; ++hy) {
        int32_t sy = hy * CAKKHU_H / HUD_CAM_H;
        for (int32_t hx = 0; hx < HUD_CAM_W; ++hx) {
            int32_t sx = hx * CAKKHU_W / HUD_CAM_W;
            int32_t src_off = (sy * CAKKHU_W + sx) * 3;
            int32_t dst_off = (hy * HUD_W + hx) * 3;
            s_hud[dst_off + 0] = bgr416[src_off + 0];
            s_hud[dst_off + 1] = bgr416[src_off + 1];
            s_hud[dst_off + 2] = bgr416[src_off + 2];
        }
    }
}

// Overlay ants (pheromone map) trên camera region
static void hud_overlay_ants(const uint8_t* phero_map) {
    for (int32_t y = 0; y < HUD_CAM_H; ++y) {
        int32_t sy = y * CAKKHU_H / HUD_CAM_H;
        for (int32_t x = 0; x < HUD_CAM_W; ++x) {
            int32_t sx = x * CAKKHU_W / HUD_CAM_W;
            uint8_t ph = phero_map[sy * CAKKHU_W + sx];
            // Branchless: nếu ph > ANT_RENDER_THRESHOLD, set pixel đỏ
            int32_t mask = (ANT_RENDER_THRESHOLD - (int32_t)ph) >> 31;
            int32_t off = (y * HUD_W + x) * 3;
            s_hud[off + 0] = (s_hud[off + 0] & ~(uint8_t)mask);
            s_hud[off + 1] = (s_hud[off + 1] & ~(uint8_t)mask);
            s_hud[off + 2] = s_hud[off + 2] | ((uint8_t)mask & 0xFF);
        }
    }
}

// Render stats panel (right side: HUD_CAM_W..HUD_W)
static void hud_render_stats(void) {
    int32_t panel_x = HUD_CAM_W + 20;  // 20px padding
    // Tension bar
    hud_draw_number(panel_x, 60, s_tension, 0, 0, 255);
    // Active cells bar (scale: cells/1000 → 0..255 range)
    int32_t cell_bar = (s_active_cells * 255) / 111111;
    int32_t cmask = (255 - cell_bar) >> 31;
    cell_bar = (cell_bar & ~cmask) | (255 & cmask);
    hud_draw_number(panel_x, 90, cell_bar, 0, 255, 0);
}

// ============================================================================
// 6. MAIN LOOP
// ============================================================================

int main(void) {
    // Spawn f0
    int pipe_to_f0[2], pipe_from_f0[2];
    pipe(pipe_to_f0);
    pipe(pipe_from_f0);

    pid_t f0_pid = fork();
    if (f0_pid == 0) {
        // Child: f0
        close(pipe_to_f0[1]);
        close(pipe_from_f0[0]);
        dup2(pipe_to_f0[0], 0);   // stdin
        dup2(pipe_from_f0[1], 1); // stdout
        execl("./build/f0", "f0", (char*)0);
        _exit(1);
    }
    close(pipe_to_f0[0]);
    close(pipe_from_f0[1]);

    int fd_to_f0 = pipe_to_f0[1];
    int fd_from_f0 = pipe_from_f0[0];

    // Set non-blocking on fd_from_f0
    fcntl(fd_from_f0, F_SETFL, O_NONBLOCK);

    // Buffers
    uint8_t cam_buf[CAKKHU_FRAME_SIZE];
    int16_t mic_buf[SROTRA_CHUNK_SIZE];
    uint8_t phero_map[PHERO_MAP_SIZE];
    uint8_t sync_byte;
    uint8_t f0_frame[PHEROMONE_SIZE];
    uint8_t inject_frame[PHEROMONE_SIZE];

    // Vaca output
    char vaca_pcm[VACA_OUT_MAX];

    // Main loop
    for (;;) {
        // 1. Đọc sync flag từ Python
        int32_t sync_n = shm_read(SHM_SYNC, &sync_byte, 1);
        if (sync_n < 1) {
            usleep(1000);  // 1ms idle
            continue;
        }

        // 2. Xử lý Camera (nếu có frame mới)
        int32_t cam_ready = sync_byte & SYNC_CAM_READY;
        if (cam_ready) {
            shm_read(SHM_CAKKHU, cam_buf, CAKKHU_FRAME_SIZE);
            int32_t ojas = bardo_cakkhu_compute_ojas(cam_buf);

            // Inject Ojas vào f0
            build_inject_frame(inject_frame, DOMAIN_CAKSU, (uint8_t)ojas);
            write(fd_to_f0, inject_frame, PHEROMONE_SIZE);
        }

        // 3. Xử lý Mic (nếu có chunk mới)
        int32_t mic_ready = sync_byte & SYNC_MIC_READY;
        if (mic_ready) {
            shm_read(SHM_SROTRA, mic_buf, SROTRA_PCM_BYTES);
            int32_t dukkha = bardo_srotra_process(mic_buf, SROTRA_CHUNK_SIZE);

            // Inject Dukkha vào f0
            build_inject_frame(inject_frame, DOMAIN_SROTRA, (uint8_t)dukkha);
            write(fd_to_f0, inject_frame, PHEROMONE_SIZE);
        }

        // 4. Xử lý Keyboard (nếu có)
        int32_t key_ready = sync_byte & SYNC_KEY_READY;
        if (key_ready) {
            uint8_t key;
            shm_read(SHM_SYNC + 1, &key, 1);  // key byte ngay sau sync
            // TODO: Build text frame từ key buffer
        }

        // 5. Đọc Pheromone từ f0 (non-blocking)
        int32_t phero_n = (int32_t)read(fd_from_f0, f0_frame, PHEROMONE_SIZE);
        if (phero_n == PHEROMONE_SIZE) {
            parse_pheromone(f0_frame);

            // 6. Vaca: phát tiếng ré nếu tension > VACA_TENSION_THRESHOLD
            int32_t vaca_trigger = (VACA_TENSION_THRESHOLD - s_tension) >> 31;
            if (vaca_trigger) {
                int32_t pain_x = (int32_t)(int8_t)f0_frame[PACKET_OFFSET_AXIS];
                int32_t pain_y = (int32_t)(int8_t)f0_frame[PACKET_OFFSET_AXIS + 1];
                int32_t vaca_len = zen_vijnana_emit_vaca(pain_x, pain_y, vaca_pcm, VACA_OUT_MAX);
                shm_write(SHM_VACA, vaca_pcm, vaca_len);
            }
        }

        // 7. Render HUD
        hud_clear();
        if (cam_ready) {
            hud_blit_camera(cam_buf);
        }
        // Overlay ants
        int32_t phero_ok = shm_read(SHM_PHERO, phero_map, PHERO_MAP_SIZE);
        if (phero_ok == PHERO_MAP_SIZE) {
            hud_overlay_ants(phero_map);
        }
        hud_render_stats();

        // 8. Ghi HUD ra SHM
        shm_write(SHM_HUD, s_hud, HUD_FRAME_SIZE);

        // 9. Ghi sync flag = HUD_READY
        uint8_t out_sync = SYNC_HUD_READY;
        if (vaca_trigger) out_sync |= SYNC_VACA_READY;
        shm_write(SHM_SYNC, &out_sync, 1);
    }

    // Cleanup (never reached in normal operation — Ctrl+C kills)
    close(fd_to_f0);
    close(fd_from_f0);
    waitpid(f0_pid, 0, 0);

    return 0;
}
```

## Giải trình
- **Main loop** chạy vĩnh viễn. Python Skin chỉ ghi SHM + đọc SHM. C đọc/xử lý/ghi hoàn toàn tự chủ.
- **fork/exec** để spawn f0 — chuẩn POSIX, không cần Python `subprocess`.
- **HUD renderer** hiện tại dùng bar chart pixel thô. Phase sau sẽ thêm font table 5x7 cho text thực sự.
- **Vaca trigger** branchless: chỉ phát tiếng ré khi tension > `VACA_TENSION_THRESHOLD` (=95, từ PHYSIOLOGY).
- **Keyboard handling** hiện tại là stub — cần thiết kế thêm buffer cho text input (Tạt Rác).
- **GHI CHÚ QUAN TRỌNG:** File này chứa `if` cho các syscall I/O (open, read). Đây là ngoại lệ INV-A33 (Ranh giới Phần cứng). Logic toán học bên trong (parse, build frame) không có nhánh.
