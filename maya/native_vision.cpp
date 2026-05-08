#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <linux/videodev2.h>
#include <stdint.h>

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

int main(int argc, char **argv) {
    printf("[NATIVE_VISION] Khoi dong Nhon Can C++ (V4L2)...\n");
    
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

    // 2. Mo Camera
    const char *dev_name = "/dev/video0";
    if (argc > 1) {
        if (argv[1][0] >= '0' && argv[1][0] <= '9') {
            static char dev_path[32];
            snprintf(dev_path, sizeof(dev_path), "/dev/video%s", argv[1]);
            dev_name = dev_path;
        }
    }
    int cam_fd = open(dev_name, O_RDWR | O_NONBLOCK, 0);
    if (cam_fd < 0) {
        perror("Khong mo duoc Camera");
        return 1;
    }

    // 3. Thiet lap V4L2 (YUYV)
    struct v4l2_format fmt;
    memset(&fmt, 0, sizeof(fmt));
    fmt.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
    fmt.fmt.pix.width = MAP_W;
    fmt.fmt.pix.height = MAP_H;
    fmt.fmt.pix.pixelformat = V4L2_PIX_FMT_YUYV;
    fmt.fmt.pix.field = V4L2_FIELD_ANY;
    
    if (ioctl(cam_fd, VIDIOC_S_FMT, &fmt) < 0) {
        perror("Loi VIDIOC_S_FMT");
    }

    // 4. Cap phat buffer (MMAP)
    struct v4l2_requestbuffers req;
    memset(&req, 0, sizeof(req));
    req.count = 4;
    req.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
    req.memory = V4L2_MEMORY_MMAP;
    
    if (ioctl(cam_fd, VIDIOC_REQBUFS, &req) < 0) {
        perror("Loi VIDIOC_REQBUFS");
        return 1;
    }

    struct buffer *buffers = (struct buffer *)calloc(req.count, sizeof(*buffers));
    for (unsigned int n_buffers = 0; n_buffers < req.count; ++n_buffers) {
        struct v4l2_buffer buf;
        memset(&buf, 0, sizeof(buf));
        buf.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        buf.memory = V4L2_MEMORY_MMAP;
        buf.index = n_buffers;
        
        if (ioctl(cam_fd, VIDIOC_QUERYBUF, &buf) < 0) {
            perror("Loi VIDIOC_QUERYBUF");
            return 1;
        }
        
        buffers[n_buffers].length = buf.length;
        buffers[n_buffers].start = mmap(NULL, buf.length, PROT_READ | PROT_WRITE, MAP_SHARED, cam_fd, buf.m.offset);
    }

    // Queue buffers
    for (unsigned int i = 0; i < req.count; ++i) {
        struct v4l2_buffer buf;
        memset(&buf, 0, sizeof(buf));
        buf.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        buf.memory = V4L2_MEMORY_MMAP;
        buf.index = i;
        ioctl(cam_fd, VIDIOC_QBUF, &buf);
    }

    // Start streaming
    enum v4l2_buf_type type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
    if (ioctl(cam_fd, VIDIOC_STREAMON, &type) < 0) {
        perror("Loi VIDIOC_STREAMON");
        return 1;
    }

    printf("[NATIVE_VISION] Da mo Nhon Can. Dang bom Ojas...\n");

    // 5. Vong lap vo han bat anh
    while (1) {
        fd_set fds;
        FD_ZERO(&fds);
        FD_SET(cam_fd, &fds);
        struct timeval tv = {2, 0};
        int r = select(cam_fd + 1, &fds, NULL, NULL, &tv);
        if (r == -1) continue;
        if (r == 0) continue; // Timeout

        struct v4l2_buffer buf;
        memset(&buf, 0, sizeof(buf));
        buf.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        buf.memory = V4L2_MEMORY_MMAP;
        if (ioctl(cam_fd, VIDIOC_DQBUF, &buf) < 0) continue;

        uint8_t *src = (uint8_t*)buffers[buf.index].start;
        // Giai ma YUYV thanh Luma và trích xuất Gradient (Sobel thô)
        int out_w = MAP_W; 
        int out_h = MAP_H;
        
        // --- PASS 1: Khởi tạo sod_img và nạp Luma ---
        sod_img frame = sod_make_image(out_w, out_h, 1);
        for (int y = 0; y < out_h; y++) {
            for (int x = 0; x < out_w; x++) {
                int src_idx = (y * fmt.fmt.pix.bytesperline) + (x * 2);
                if (src_idx >= (int)buf.length) break;
                frame.data[y * out_w + x] = (float)src[src_idx] / 255.0f;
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

        // Giải phóng tài nguyên SOD
        if (pBox) sod_image_blob_boxes_release(pBox);
        sod_free_image(frame);

        // --- PASS 3: Dịch Bounding Box thành Giếng Trọng Lực Ojas & Rise-Clamp Rupa ---

        for (int y = 0; y < out_h; y++) {
            for (int x = 0; x < out_w; x++) {
                int src_idx = (y * fmt.fmt.pix.bytesperline) + (x * 2); // 2 bytes per pixel (YUYV)
                if (src_idx >= (int)buf.length) break;
                
                uint8_t luma = src[src_idx]; // Y channel
                int dest_idx = (y * out_w + x) * 5;

                // 1. RUPA: Lực Cản (Vật Cản) từ Sobel Edge Detection thô
                uint8_t luma_right = (x + 1 < out_w) ? src[src_idx + 2] : luma;
                uint8_t luma_bottom = (y + 1 < out_h) ? src[src_idx + fmt.fmt.pix.bytesperline] : luma;
                
                int sobel_x = abs((int)luma_right - (int)luma);
                int sobel_y = abs((int)luma_bottom - (int)luma);
                int current_edge = clamp_u8(sobel_x + sobel_y);

                // Noise Gate: Cắt đứt nhiễu màn hình
                if (current_edge < 40) current_edge = 0; 

                // Temporal Matrix EMA (Selective Stabilization với Rise-Clamp)
                uint8_t prev_edge = loka_mmap[dest_idx + 1]; // LOKA_G_RUPA = 1
                uint8_t smooth_edge;

                if (current_edge > prev_edge) {
                    // Rise Clamp: Xây tường từ từ (Tối đa +30 mỗi frame) chống Camera Flash
                    int next_edge = (int)prev_edge + 30;
                    smooth_edge = (current_edge < next_edge) ? current_edge : clamp_u8(next_edge);
                } else {
                    // Asymmetric Decay: Tường sụp từ từ (-25% mỗi frame)
                    smooth_edge = (prev_edge * 3) >> 2;
                }

                loka_mmap[dest_idx + 1] = smooth_edge; // Kênh 1: Rupa
                
                // 2. OJAS: Ma Trận Trọng Lực (Semantic Masking chống nghiện bóng đèn)
                if (x > bbox_left && x < bbox_right && y > bbox_top && y < bbox_bottom) {
                    uint8_t ojas = (luma > 100) ? luma : 0;
                    loka_mmap[dest_idx + 0] = ojas; // Semantic Heat
                } else {
                    loka_mmap[dest_idx + 0] = 0;    // Ambient Heat = 0 (Bị triệt tiêu)
                }
            }
        }

        // Re-queue
        ioctl(cam_fd, VIDIOC_QBUF, &buf);
    }

    return 0;
}
