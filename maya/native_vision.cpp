#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <linux/videodev2.h>
#include <stdint.h>
#include <math.h>

#define MAP_W 416
#define MAP_H 416
#define LOKA_SIZE (MAP_W * MAP_H * 5)

extern "C" {
#include "sod.h"
}

struct buffer {
    void *start;
    size_t length;
};

// Hàm kẹp bit O(1)
static inline uint8_t clamp_u8(int val) {
    if (val < 0) return 0;
    if (val > 255) return 255;
    return val;
}

// [MỚI] Hàm Parabola nội bộ của Maya (Tôn trọng INV-BARDO-004)
// Tích hợp Virtual Cap (Bình Nguyên Ảo) - Đỉnh tự phẳng ở 255
static inline int maya_parabola_cap(int x, int K, int shift) {
    if (x < 0 || x > K) return 0; // Đột tử ngoài biên
    int val = (x * (K - x)) >> shift;
    return val > 255 ? 255 : val; // Cap ảo tạo Bình Nguyên
}

// Tính Hue tốc độ cao (0-255) giữ trọn Topology Vòng
static inline uint8_t fast_hue_u8(uint8_t r, uint8_t g, uint8_t b) {
    uint8_t max_val = (r > g) ? ((r > b) ? r : b) : ((g > b) ? g : b);
    uint8_t min_val = (r < g) ? ((r < b) ? r : b) : ((g < b) ? g : b);
    uint8_t delta = max_val - min_val;
    if (delta == 0) return 0;
    
    int hue;
    if (max_val == r)      hue = 43 * (g - b) / delta;
    else if (max_val == g) hue = 85 + 43 * (b - r) / delta;
    else                   hue = 171 + 43 * (r - g) / delta;
    
    if (hue < 0) hue += 256;
    return (uint8_t)hue;
}

// Khoảng cách vòng O(1)
static inline int circular_diff(uint8_t h1, uint8_t h2) {
    int diff = (int)h1 - (int)h2;
    if (diff > 128) diff = 256 - diff;
    else if (diff < -128) diff = 256 + diff;
    return abs(diff);
}

// Ký ức thời gian tĩnh (Q8.8 Fixed Point) - Không xài Heap
// 416x416 x 2 bytes = 346 KB (Cache-friendly, deterministic)
static uint16_t ema_hue[MAP_W * MAP_H];

int main(int argc, char **argv) {
    printf("[NATIVE_VISION] Khoi dong Nhon Can C++...\n");
    
    // 1. Ket noi SHM Loka
    int loka_fd = open("/dev/shm/citta_loka.bin", O_RDWR);
    if (loka_fd < 0) {
        perror("Khong mo duoc SHM_LOKA");
        return 1;
    }
    uint8_t* loka_mmap = (uint8_t*)mmap(NULL, LOKA_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, loka_fd, 0);
    if (loka_mmap == MAP_FAILED) {
        perror("Loi mmap Loka");
        return 1;
    }

    int is_http = 0;
    const char *dev_name = "/dev/video0";
    if (argc > 1) {
        if (strncmp(argv[1], "http", 4) == 0) {
            is_http = 1;
            printf("[NATIVE_VISION] Phat hien HTTP IP Webcam. Chuyen sang che do RAMDisk Polling.\n");
        } else if (argv[1][0] >= '0' && argv[1][0] <= '9') {
            static char dev_path[32];
            snprintf(dev_path, sizeof(dev_path), "/dev/video%s", argv[1]);
            dev_name = dev_path;
        }
    }

    int cam_fd = -1;
    struct buffer *buffers = NULL;
    struct v4l2_format fmt;
    int req_count = 4;

    if (!is_http) {
        cam_fd = open(dev_name, O_RDWR | O_NONBLOCK, 0);
        if (cam_fd < 0) {
            perror("Khong mo duoc Camera V4L2");
            return 1;
        }

        memset(&fmt, 0, sizeof(fmt));
        fmt.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        fmt.fmt.pix.width = MAP_W;
        fmt.fmt.pix.height = MAP_H;
        fmt.fmt.pix.pixelformat = V4L2_PIX_FMT_YUYV;
        fmt.fmt.pix.field = V4L2_FIELD_ANY;
        ioctl(cam_fd, VIDIOC_S_FMT, &fmt);

        struct v4l2_requestbuffers req;
        memset(&req, 0, sizeof(req));
        req.count = req_count;
        req.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        req.memory = V4L2_MEMORY_MMAP;
        ioctl(cam_fd, VIDIOC_REQBUFS, &req);

        buffers = (struct buffer *)calloc(req.count, sizeof(*buffers));
        for (unsigned int n_buffers = 0; n_buffers < req.count; ++n_buffers) {
            struct v4l2_buffer buf;
            memset(&buf, 0, sizeof(buf));
            buf.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
            buf.memory = V4L2_MEMORY_MMAP;
            buf.index = n_buffers;
            ioctl(cam_fd, VIDIOC_QUERYBUF, &buf);
            buffers[n_buffers].length = buf.length;
            buffers[n_buffers].start = mmap(NULL, buf.length, PROT_READ | PROT_WRITE, MAP_SHARED, cam_fd, buf.m.offset);
            ioctl(cam_fd, VIDIOC_QBUF, &buf);
        }

        enum v4l2_buf_type type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        ioctl(cam_fd, VIDIOC_STREAMON, &type);
    }

    printf("[NATIVE_VISION] Da mo Nhon Can. Dang bom Ojas...\n");

    while (1) {
        sod_img frame;
        int out_w = MAP_W; 
        int out_h = MAP_H;
        struct v4l2_buffer buf;

        if (is_http) {
            // [SYNC_FIX] C++ tự quản lý Fetch và Atomic Rename, bên ngoài không cần biết!
            static char cmd[512];
            snprintf(cmd, sizeof(cmd), "curl -s --connect-timeout 1 -m 1 %s > /dev/shm/shot_tmp.jpg && mv /dev/shm/shot_tmp.jpg /dev/shm/shot.jpg", argv[1]);
            system(cmd);

            // Đọc từ RAMDisk (Lúc này chắc chắn file đã toàn vẹn do 'mv' là atomic)
            frame = sod_img_load_color("/dev/shm/shot.jpg");
            if (frame.data == NULL) {
                usleep(50000); // 50ms
                continue;
            }
            // SOD có thể load size khác, ta scale lại cho đúng kích thước ma trận Loka
            if (frame.w != MAP_W || frame.h != MAP_H) {
                sod_img resized = sod_resize_image(frame, MAP_W, MAP_H);
                sod_free_image(frame);
                frame = resized;
            }
        } else {
            fd_set fds;
            FD_ZERO(&fds);
            FD_SET(cam_fd, &fds);
            struct timeval tv = {2, 0};
            int r = select(cam_fd + 1, &fds, NULL, NULL, &tv);
            if (r <= 0) continue;

            memset(&buf, 0, sizeof(buf));
            buf.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
            buf.memory = V4L2_MEMORY_MMAP;
            if (ioctl(cam_fd, VIDIOC_DQBUF, &buf) < 0) continue;

            uint8_t *src = (uint8_t*)buffers[buf.index].start;
            frame = sod_make_image(out_w, out_h, 3);
            for (int y = 0; y < out_h; y++) {
                for (int x = 0; x < out_w; x++) {
                    int src_idx = (y * fmt.fmt.pix.bytesperline) + (x * 2);
                    if (src_idx >= (int)buf.length) break;
                    float luma = (float)src[src_idx] / 255.0f;
                    frame.data[0 * out_w * out_h + y * out_w + x] = luma; // R
                    frame.data[1 * out_w * out_h + y * out_w + x] = luma; // G
                    frame.data[2 * out_w * out_h + y * out_w + x] = luma; // B
                }
            }
        }

        // --- PASS 2: Rút xương SOD (Connected Component Labeling) ---
        sod_box *pBox = NULL;
        int nBox = 0;
        sod_image_find_blobs(frame, &pBox, &nBox, NULL);
        
        int max_area = 0;
        int max_idx = -1;
        for (int i = 0; i < nBox; i++) {
            int area = pBox[i].w * pBox[i].h;
            if (area > max_area) {
                max_area = area;
                max_idx = i;
            }
        }

        int bbox_left = -1, bbox_right = -1, bbox_top = -1, bbox_bottom = -1;
        if (max_idx >= 0) {
            bbox_left = pBox[max_idx].x;
            bbox_top = pBox[max_idx].y;
            bbox_right = pBox[max_idx].x + pBox[max_idx].w;
            bbox_bottom = pBox[max_idx].y + pBox[max_idx].h;
        }

        if (pBox) sod_image_blob_boxes_release(pBox);

        // --- PASS 3: Dịch Bounding Box thành Giếng Trọng Lực Ojas & Rise-Clamp Rupa ---
        int c_size = out_w * out_h;
        for (int y = 0; y < out_h; y++) {
            for (int x = 0; x < out_w; x++) {
                int dest_idx = (y * out_w + x) * 5;
                int ema_idx = y * out_w + x;
                
                uint8_t r = (uint8_t)(frame.data[0 * c_size + ema_idx] * 255.0f);
                uint8_t g = (uint8_t)(frame.data[1 * c_size + ema_idx] * 255.0f);
                uint8_t b = (uint8_t)(frame.data[2 * c_size + ema_idx] * 255.0f);
                
                // Luma thô (Trung bình)
                uint8_t luma = (r + g + b) / 3;
                
                // [MỚI] Lớp 1: Lọc nhiễu hạt bằng Saturation
                uint8_t cmax = (r > g) ? ((r > b) ? r : b) : ((g > b) ? g : b);
                uint8_t cmin = (r < g) ? ((r < b) ? r : b) : ((g < b) ? g : b);
                uint8_t sat = cmax - cmin;
                
                // Tính Hue trực tiếp, không cắt gắt
                uint8_t current_hue = fast_hue_u8(r, g, b);

                // Cập nhật Temporal EMA Hue (Fixed-Point Circular)
                int ema_val = ema_hue[ema_idx] >> 8;
                int diff_to_ema = (int)current_hue - ema_val;
                if (diff_to_ema > 128) diff_to_ema -= 256;
                else if (diff_to_ema < -128) diff_to_ema += 256;
                
                // Alpha = 1/16 (Lưu ảnh võng mạc dài hơn 4 lần)
                ema_hue[ema_idx] += (diff_to_ema << 4);
                uint8_t updated_ema = ema_hue[ema_idx] >> 8;

                // 1. RUPA: Tính Spatial Sobel trên Hue (Ma sát tĩnh)
                uint8_t hue_right = current_hue;
                uint8_t hue_bottom = current_hue;
                
                if (x + 1 < out_w) {
                    int idx_r = y * out_w + (x + 1);
                    uint8_t r_r = (uint8_t)(frame.data[0 * c_size + idx_r] * 255.0f);
                    uint8_t g_r = (uint8_t)(frame.data[1 * c_size + idx_r] * 255.0f);
                    uint8_t b_r = (uint8_t)(frame.data[2 * c_size + idx_r] * 255.0f);
                    hue_right = fast_hue_u8(r_r, g_r, b_r);
                }
                if (y + 1 < out_h) {
                    int idx_b = (y + 1) * out_w + x;
                    uint8_t r_b = (uint8_t)(frame.data[0 * c_size + idx_b] * 255.0f);
                    uint8_t g_b = (uint8_t)(frame.data[1 * c_size + idx_b] * 255.0f);
                    uint8_t b_b = (uint8_t)(frame.data[2 * c_size + idx_b] * 255.0f);
                    hue_bottom = fast_hue_u8(r_b, g_b, b_b);
                }
                
                int diff_x = circular_diff(hue_right, current_hue);
                int diff_y = circular_diff(hue_bottom, current_hue);
                int diff_t = circular_diff(current_hue, updated_ema); // Temporal difference (Ma sát động)

                // [MỚI] V4.2: Tích hợp Vùng Chết (Deadzone)
                // Đạo hàm của Parabola tại x=0 là cực đại. Cần dời đồ thị sang phải.
                // Nếu sat < 15 hoặc diff_t < 8 -> Input vào Parabola < 0 -> Bị giết chết tại chốt (x < 0).
                int sat_weight = maya_parabola_cap(sat - 15, 255, 2);
                int temp_weight = maya_parabola_cap(diff_t - 8, 255, 2);
                
                // Cạnh biên gộp tĩnh & động
                int raw_edge = (diff_x + diff_y + diff_t) * 2;
                
                // Mờ ban đầu -> Sáng giữ lâu -> Đột tử chết
                int filtered_edge = (raw_edge * sat_weight) >> 8;
                filtered_edge = (filtered_edge * temp_weight) >> 8;

                // [MỚI] V5: ISO / Digital Gain (Khuếch đại tín hiệu sau màng lọc)
                int iso_gain = 3;
                filtered_edge = filtered_edge * iso_gain;
                
                int current_edge = clamp_u8(filtered_edge);

                uint8_t prev_edge = loka_mmap[dest_idx + 1]; 
                uint8_t smooth_edge;

                if (current_edge > prev_edge) {
                    int next_edge = (int)prev_edge + 30;
                    smooth_edge = (current_edge < next_edge) ? current_edge : clamp_u8(next_edge);
                } else {
                    smooth_edge = (prev_edge * 3) >> 2;
                }

                // [EVO-77 Ontology Lock] Cắt trần vật lý vô cơ ở mức 128
                // Đảm bảo cạnh bàn/Sobel không bao giờ bị PDE nhầm thành Xác chết (255)
                if (smooth_edge > 128) smooth_edge = 128;
                
                loka_mmap[dest_idx + 1] = smooth_edge; 
                
                // 2. OJAS: Ma Trận Trọng Lực (Gravity Well Gradient)
                if (x > bbox_left && x < bbox_right && y > bbox_top && y < bbox_bottom) {
                    int cx = (bbox_left + bbox_right) / 2;
                    int cy = (bbox_top + bbox_bottom) / 2;
                    int half_w = (bbox_right - bbox_left) / 2;
                    int half_h = (bbox_bottom - bbox_top) / 2;
                    if (half_w == 0) half_w = 1;
                    if (half_h == 0) half_h = 1;

                    // Chebyshev distance ratio
                    int dx = abs(x - cx);
                    int dy = abs(y - cy);
                    
                    int dist_ratio_x = (dx * 255) / half_w;
                    int dist_ratio_y = (dy * 255) / half_h;
                    int max_ratio = (dist_ratio_x > dist_ratio_y) ? dist_ratio_x : dist_ratio_y;
                    
                    int ojas_val = 255 - max_ratio;
                    if (ojas_val < 0) ojas_val = 0;
                    
                    // [SKIN_FILTER] Lọc Da Người (Màu cam/đỏ: Hue 0-25 hoặc 240-255, R>G, R>B)
                    // Đây là Lực chú ý tĩnh (Tonic Attention) cực kỳ mạnh với khuôn mặt
                    bool is_skin = (current_hue < 25 || current_hue > 240) && (r > g + 15) && (r > b + 15) && (luma > 60);
                    int tonic_base = is_skin ? 180 : 0;
                    if (ojas_val < tonic_base) ojas_val = tonic_base;
                    
                    // Ojas = Tonic Attention (Semantic Bounding Box + Skin) + Phasic Attention (Động năng màu sắc)
                    int phasic_bonus = diff_t * 2; 
                    int final_ojas = ojas_val + phasic_bonus;
                    if (final_ojas > 255) final_ojas = 255;
                    
                    loka_mmap[dest_idx + 0] = (luma > 40) ? clamp_u8(final_ojas) : 0;
                } else {
                    loka_mmap[dest_idx + 0] = 0;
                }
            }
        }

        sod_free_image(frame);

        if (!is_http) {
            ioctl(cam_fd, VIDIOC_QBUF, &buf);
        } else {
            usleep(30000); // 30ms sleep cho HTTP mode (~30fps)
        }
    }

    return 0;
}
