# SANDBOX: Kiến Trúc Song Song Lục Căn — Cakkhu+Bardo & Srotra+Bardo

> **Ngày:** 28/04/2026
> **Mục đích:** Thiết kế bản đồ ống dẫn cho 2 giác quan (Mắt & Tai) chạy song song qua Python Gateway (`bardo/camera_gateway.py`), liệt kê thư viện ngoài cần dùng và vạch ranh giới giữa Python (ống dẫn) và C++ (xương thịt).

---

## 1. Hiện Trạng: Cakkhu (Mắt) — ĐÃ CÓ nhưng THIẾU DA

### 1.1 Cái đã có
| Thành phần | File | Trạng thái |
|---|---|---|
| Camera IP capture | `bardo/camera_gateway.py:114` | ✅ Hoạt động (`cv2.VideoCapture`) |
| Bơm Ojas (Motion Diff) | `bardo/camera_gateway.py:156-168` | ✅ Hoạt động (diff grayscale → Ojas 0-255) |
| Inject Ojas → Lõi f0 | `bardo/camera_gateway.py:100-107` | ✅ Hoạt động (32-byte frame qua STDIN Pipe) |
| Cakkhu_eye C++ binary | `kaya/indriya/cakkhu_bardo.c` | ✅ Biên dịch được, nhận RGB 416x416 |
| HUD hiển thị | `bardo/camera_gateway.py:182-200` | ✅ OpenCV HUD Khổ Hạnh |

### 1.2 Cái THIẾU (maya_yantra.js cũ có nhưng chưa port)
| Chức năng cũ (JS) | File gốc | Cần gì ở Python bardo? |
|---|---|---|
| `computeCakkhuOjas(bbox)` | `maya_yantra.js:72-78` | ❌ Chưa có. Hiện tại dùng Motion Diff thay cho BBox Claustrophobia. Nếu muốn dùng BBox thật (YOLO output), cần đọc BBox từ `cakkhu_eye` STDOUT |
| Shadow Ojas (Habituation) | `camera_gateway.py:163-166` | ✅ ĐÃ CÓ. Port thành công (attenuation branchless) |

### 1.3 Thư viện ngoài đang dùng cho Cakkhu
```
cv2 (OpenCV)  — Camera capture + HUD display + image processing
numpy         — Array math (grayscale diff, pheromone map)
```

---

## 2. Hiện Trạng: Srotra (Tai) — HOÀN TOÀN TRỐNG

### 2.1 C++ đã có (nhưng rỗng ruột)
| File | Trạng thái | Ghi chú |
|---|---|---|
| `kaya/indriya/srota_yantra.cpp` (12KB) | ⚠️ Khung xương | Chứa cấu trúc Graph cho Whisper Encoder, nhưng các OP inference (MUL_MAT, CONV_1D, GELU) đã bị xóa sạch bởi Agent cũ. Cần viết lại bằng Q16.16 Fixed-Point. *(Evidence: [25042006_ngay9.md:L745](file:///home/ngokhoi/Documents/Soulbound/docs/NhatKy/ARCHIVE/25042006_ngay9.md#L745))* |
| `kaya/indriya/srota_rakta.cpp` (8.7KB) | ⚠️ Khung xương | DSP pipeline: Mel Spectrogram computation. Cũng bị rỗng ruột. |
| `kaya/indriya/srota_citta.h` | ✅ Header | Khai báo interface |
| `kaya/indriya/srota_citta_ganita.h` (4.3KB) | ✅ Toán học | Chứa các hàm Q16 cơ bản (sin, mul) |
| `kaya/indriya/srota_softmax.h` (2.3KB) | ✅ Softmax | Fixed-point softmax cho Attention layer |

### 2.2 Python bardo — CHƯA CÓ GÌ cho Tai
Hiện tại `camera_gateway.py` **không có bất kỳ dòng code nào** liên quan đến Microphone hay Audio.

### 2.3 Thư viện ngoài CẦN THÊM cho Srotra

| Thư viện | Vai trò cụ thể | Kích thước | Hợp lệ Axiom? |
|---|---|---|---|
| **`sounddevice`** | Mở ống Microphone (PCM int16, 8kHz mono). Callback-based, nhẹ hơn PyAudio. Không cần PortAudio build riêng trên Linux (dùng ALSA backend có sẵn). | ~50KB | ✅ Ống dẫn vô thức. Chỉ trả mảng byte thô. |
| **`numpy`** | Đã có sẵn. Dùng thêm cho: `np.fft.rfft()` (FFT), mel filterbank matrix multiply. | Đã cài | ✅ |

**KHÔNG CẦN thêm thư viện nào khác.** FFT và Mel Spectrogram đều có thể tính bằng `numpy` thuần túy (~20 dòng code). Không cần `librosa`, `scipy`, hay `torchaudio`.

---

## 3. Kiến Trúc Song Song: 2 Trục Giác Quan

```
┌─────────────────────────────────────────────────────────────────────┐
│                    PYTHON BARDO (camera_gateway.py)                │
│                                                                     │
│  ┌──────────────────────┐        ┌──────────────────────┐          │
│  │   TRỤC CAKKHU (MẮT)  │        │   TRỤC SROTRA (TAI)  │          │
│  │                      │        │                      │          │
│  │  cv2.VideoCapture()  │        │  sounddevice.Stream() │          │
│  │        │             │        │        │             │          │
│  │        ▼             │        │        ▼             │          │
│  │  Grayscale Diff      │        │  numpy FFT → Mel     │          │
│  │  (Motion → Ojas)     │        │  Spectrogram         │          │
│  │        │             │        │        │             │          │
│  │        ▼             │        │        ▼             │          │
│  │  [BBox từ cakkhu_eye]│        │  Pipe → srota_encoder │          │
│  │        │             │        │  (C++ Q16 inference)  │          │
│  │        │             │        │        │             │          │
│  │        ▼             │        │        ▼             │          │
│  │  Ojas Cakkhu (1byte) │        │  Dukkha Srota (1byte)│          │
│  └────────┬─────────────┘        └────────┬─────────────┘          │
│           │                               │                        │
│           └───────────┬───────────────────┘                        │
│                       ▼                                            │
│              ┌─────────────────┐                                   │
│              │ BUILD 32-BYTE   │                                   │
│              │ FRAME & INJECT  │                                   │
│              │ → f0 STDIN Pipe │                                   │
│              └────────┬────────┘                                   │
│                       │                                            │
│                       ▼                                            │
│              ┌─────────────────┐                                   │
│              │ f0 STDOUT →     │                                   │
│              │ Pheromone 32b   │                                   │
│              │ → Tension Vector│                                   │
│              └────────┬────────┘                                   │
│                       │                                            │
│           ┌───────────┴───────────────────┐                        │
│           ▼                               ▼                        │
│  ┌──────────────────────┐        ┌──────────────────────┐          │
│  │   TRỤC HUD (HIỂN THỊ)│        │   TRỤC VACA (MIỆNG)  │          │
│  │  cv2.imshow() + Stats│        │  Pipe → vaca binary  │          │
│  │  Ant Map overlay     │        │  Catmull-Clark 1D    │          │
│  │                      │        │  → PCM → sounddevice │          │
│  └──────────────────────┘        └──────────────────────┘          │
│                                                                     │
└─────────────────────────────────────────────────────────────────────┘
```

---

## 4. Bảng Tổng Hợp Thư Viện Ngoài cho Bardo

### ĐÃ CÓ (không cần cài thêm)
| Thư viện | Phục vụ | Import hiện tại |
|---|---|---|
| `cv2` | Cakkhu (Camera) + HUD | `camera_gateway.py:1` |
| `numpy` | Toán mảng cho cả Cakkhu + Srotra + Vaca | `camera_gateway.py:4` |
| `subprocess` | Spawn f0, cakkhu_eye, srota_encoder, vaca | `camera_gateway.py:2` |

### CẦN CÀI THÊM (duy nhất 1 thư viện)
| Thư viện | Phục vụ | Lệnh cài |
|---|---|---|
| `sounddevice` | Mở MIC (input PCM) + Phát LOA (output PCM từ Vaca) | `pip install sounddevice` |

### CẤM TUYỆT ĐỐI
| Thư viện | Lý do cấm |
|---|---|
| `whisper` (Python) | Chứa Decoder + Tokenizer. Anti-Semantic A45. |
| `librosa` | Quá nặng, kéo theo scipy. Chỉ cần `numpy.fft` là đủ. |
| `torch` / `tensorflow` | Framework ML cồng kềnh. Cấp phát động. |
| `speechrecognition` | NLP ngữ nghĩa. Cấm chết. |
| `pyttsx3` / `gTTS` | Text-to-Speech ngữ nghĩa. Vaca dùng Catmull-Clark. |
| `flask` / `fastapi` | Maya đã chết. Không hồi sinh Web. |

---

## 5. Kế Hoạch Thi Hành Song Song

### Trục A: Cakkhu + Bardo (Đang hoạt động — Cần bổ sung)
- [x] Camera IP capture qua OpenCV
- [x] Motion Diff → Ojas → Inject f0
- [x] HUD Khổ Hạnh
- [ ] Đọc BBox output từ `cakkhu_eye` STDOUT (thay vì chỉ dùng Motion Diff)
- [ ] Tính `computeCakkhuOjas(bbox)` = Claustrophobia (diện tích BBox / diện tích frame)

### Trục B: Srotra + Bardo (CHƯA BẮT ĐẦU — Ưu tiên cao)
- [ ] Cài `sounddevice`, mở stream Microphone (PCM int16, 8kHz, mono)
- [ ] Viết hàm `compute_mel_spectrogram(pcm_chunk)` bằng `numpy.fft.rfft` (~20 dòng)
- [ ] Spawn `srota_encoder` C++ binary, pipe Mel vào STDIN
- [ ] Nhận 1 byte Dukkha từ STDOUT, nhồi vào 32-byte frame cho f0
- [ ] Viết hàm `compute_srotra_ojas(pcm_chunk)` = RMS → Ojas (port từ `maya_yantra.js:58-69`)

### Trục C: Vaca + Bardo (CÓ C++ — Cần nối ống)
- [x] `bardo/vaca.cpp` — Catmull-Clark 1D đã viết xong
- [ ] Biên dịch `vaca.cpp` thành binary riêng (hoặc shared lib `.so`)
- [ ] Python bắt Pheromone từ f0, pipe Tension Vector vào Vaca binary
- [ ] Nhận PCM output từ Vaca, phát ra loa qua `sounddevice`

---

## 6. Mel Spectrogram bằng Numpy thuần (Sketch)

```python
# ---- KHÔNG PHẢI CODE CHÍNH THỨC, CHỈ LÀ SKETCH THIẾT KẾ ----
# Mel filterbank: 40 bộ lọc, FFT 512 điểm, sample rate 8000Hz

MEL_N_FILTERS = 40
FFT_SIZE = 512
SAMPLE_RATE = 8000

def hz_to_mel(hz):
    return 2595 * np.log10(1 + hz / 700)

def mel_to_hz(mel):
    return 700 * (10 ** (mel / 2595) - 1)

def build_mel_filterbank():
    mel_min = hz_to_mel(0)
    mel_max = hz_to_mel(SAMPLE_RATE / 2)
    mel_points = np.linspace(mel_min, mel_max, MEL_N_FILTERS + 2)
    hz_points = mel_to_hz(mel_points)
    bin_points = np.floor((FFT_SIZE + 1) * hz_points / SAMPLE_RATE).astype(int)
    
    filters = np.zeros((MEL_N_FILTERS, FFT_SIZE // 2 + 1))
    for i in range(MEL_N_FILTERS):
        left = bin_points[i]
        center = bin_points[i + 1]
        right = bin_points[i + 2]
        for j in range(left, center):
            filters[i, j] = (j - left) / max(center - left, 1)
        for j in range(center, right):
            filters[i, j] = (right - j) / max(right - center, 1)
    return filters

MEL_FILTERS = build_mel_filterbank()  # Tính 1 lần lúc khởi động

def compute_mel(pcm_int16):
    # pcm_int16: numpy array int16, length = FFT_SIZE
    windowed = pcm_int16.astype(np.float32) * np.hanning(FFT_SIZE)
    spectrum = np.abs(np.fft.rfft(windowed))
    mel_energy = MEL_FILTERS @ spectrum
    # Log mel (tránh log(0))
    mel_log = np.log(mel_energy + 1e-6)
    return mel_log  # shape: (40,) — 40 giá trị float → pipe sang C++ srota
```

> ⚠️ **GHI CHÚ:** Sketch trên dùng `float32` vì đây là tầng Python Bardo (ống dẫn). Phần C++ Srota Encoder sẽ nhận mảng này và chuyển sang Q16.16 Fixed-Point nội bộ. Python chỉ là người vận chuyển, không phải người suy nghĩ.

---

## 7. Kiến Trúc C-First: Python Chỉ Là Tấm Da Mỏng

### 7.1 Nguyên tắc: Python = Hardware Bridge, C = Mọi thứ còn lại

Mục tiêu: **Python chỉ mở/đóng ống phần cứng.** Toàn bộ logic xử lý, toán học, giao thức 32-byte đều nằm trong C/C++.

### 7.2 Bản đồ phân chia

| Chức năng | Hiện tại (Python) | Chuyển sang C? | Lý do |
|---|---|---|---|
| **Camera capture** (`cv2.VideoCapture`) | `camera_gateway.py:114` | ❌ GIỮ Python | OpenCV Python binding là cách nhẹ nhất để mở IP Webcam. C cũng dùng được OpenCV nhưng cần link thêm thư viện, compile phức tạp hơn. |
| **Mic capture** (`sounddevice`) | Chưa có | ❌ GIỮ Python | `sounddevice` wrap ALSA backend sẵn. Viết C gọi ALSA trực tiếp được nhưng boilerplate rất dài. |
| **HUD display** (`cv2.imshow`) | `camera_gateway.py:200` | ❌ GIỮ Python | Cần cửa sổ GUI. OpenCV Python là đơn giản nhất. |
| **Speaker output** (`sounddevice.play`) | Chưa có | ❌ GIỮ Python | Tương tự Mic — wrapper ALSA. |
| **Keyboard input** (`cv2.waitKey`) | `camera_gateway.py:201` | ❌ GIỮ Python | Gắn liền với cv2.imshow window. |
| ─── *RANH GIỚI* ─── | ─── | ─── | ─── |
| **Motion Diff → Ojas** | `camera_gateway.py:155-168` | ✅ **CHUYỂN C** | Phép trừ mảng grayscale + sum + normalize. Thuần toán tĩnh. |
| **Mel Spectrogram (FFT + filterbank)** | Chưa có (sketch) | ✅ **CHUYỂN C** | FFT 512 điểm + ma trận nhân 40 bộ lọc. C nhanh hơn numpy gấp 10x và tránh float Python. |
| **Peshana crush (text hash)** | `camera_gateway.py:85-90` | ✅ **CHUYỂN C** | Đã có sẵn trong `maya_peshana.c`. Chỉ cần gọi. |
| **Build 32-byte frame** | `camera_gateway.py:92-107` | ✅ **CHUYỂN C** | Pack byte. 5 dòng C. |
| **Parse Pheromone (32-byte)** | `camera_gateway.py:53-68` | ✅ **CHUYỂN C** | Unpack byte + tính Tension. Trivial C. |
| **Shadow Ojas (Habituation)** | `camera_gateway.py:163-166` | ✅ **CHUYỂN C** | Phép trừ + shift. 3 dòng C. |
| **HUD rendering (text overlay, ant map)** | `camera_gateway.py:182-198` | ✅ **CHUYỂN C** | C viết pixel trực tiếp lên framebuffer (mảng byte). Python chỉ nhận mảng đã render xong rồi `imshow()`. |
| **Srotra RMS → Ojas** | Chưa có (port từ JS) | ✅ **VIẾT C LUÔN** | Tổng bình phương int16 + sqrt. Pure math. |
| **Vaca Catmull-Clark** | `bardo/vaca.cpp` (đã có) | ✅ ĐÃ LÀ C | Hoàn chỉnh. |

### 7.3 Kiến trúc mới: 1 Binary C "Bardo Gateway" + 1 Skin Python

```
┌────────────────────────────────────────────────────────────────────┐
│  PYTHON SKIN (~50 dòng) — CHỈ MỞ ỐNG PHẦN CỨNG                 │
│                                                                    │
│  ┌──────────┐  ┌──────────┐  ┌──────────┐  ┌──────────┐          │
│  │ cv2.cap  │  │ sd.mic   │  │ cv2.show │  │ sd.play  │          │
│  │ (Camera) │  │ (Micro)  │  │ (Màn hình)│  │ (Loa)   │          │
│  └────┬─────┘  └────┬─────┘  └────▲─────┘  └────▲─────┘          │
│       │ RAW         │ PCM         │ RGBA        │ PCM             │
│       │ BGR         │ int16       │ rendered    │ int16           │
│       ▼             ▼             │             │                 │
│  ═══════════ SHARED MEMORY / PIPE ═══════════════                 │
└────────┬────────────┬─────────────┬─────────────┬─────────────────┘
         │            │             │             │
         ▼            ▼             │             │
┌────────────────────────────────────────────────────────────────────┐
│  C BINARY: bardo_gateway  (TOÀN BỘ LOGIC)                       │
│                                                                    │
│  ┌─────────────┐  ┌─────────────┐                                │
│  │ motion_diff │  │ mel_fft     │                                │
│  │ → ojas      │  │ → dukkha    │                                │
│  └──────┬──────┘  └──────┬──────┘                                │
│         │                │                                        │
│         └───────┬────────┘                                        │
│                 ▼                                                  │
│         ┌───────────────┐                                         │
│         │ build_frame() │ 32-byte                                 │
│         └───────┬───────┘                                         │
│                 │ STDIN pipe                                      │
│                 ▼                                                  │
│         ┌───────────────┐                                         │
│         │     f0        │ (Lõi CittaCore)                        │
│         └───────┬───────┘                                         │
│                 │ STDOUT 32-byte pheromone                        │
│                 ▼                                                  │
│         ┌───────────────┐      ┌───────────────┐                 │
│         │ parse_phero() │──────│ render_hud()  │──→ RGBA ra shm  │
│         └───────┬───────┘      └───────────────┘                 │
│                 │                                                  │
│                 ▼                                                  │
│         ┌───────────────┐                                         │
│         │ vaca.cpp      │──→ PCM ra shm                          │
│         │ Catmull-Clark │                                         │
│         └───────────────┘                                         │
└────────────────────────────────────────────────────────────────────┘
```

### 7.4 Cơ chế giao tiếp Python ↔ C

| Kênh | Hướng | Dữ liệu | Cơ chế |
|---|---|---|---|
| Camera frame | Python → C | BGR 416×416×3 = 519,168 bytes | `/dev/shm/bardo_cakkhu.bin` (Shared Memory) |
| Mic audio | Python → C | PCM int16 512 samples = 1,024 bytes | `/dev/shm/bardo_srotra.bin` |
| HUD rendered | C → Python | BGRA 1100×600×3 = 1,980,000 bytes | `/dev/shm/bardo_hud.bin` |
| Vaca audio | C → Python | PCM int16 buffer | `/dev/shm/bardo_vaca.bin` |
| Sync signal | Python ↔ C | 1 byte flag | `/dev/shm/bardo_sync.bin` |

> **Tại sao dùng `/dev/shm`?** Đây là RAM disk, tốc độ đọc/ghi = tốc độ RAM. Không chạm ổ cứng. Zero-copy nếu dùng `mmap`. Đây là cơ chế **nhanh nhất có thể** để 2 tiến trình giao tiếp trên Linux mà không cần Socket/HTTP.

### 7.5 Python Skin sau khi tái cấu trúc (Sketch ~50 dòng)

```python
# ---- SKETCH — KHÔNG PHẢI CODE CHÍNH THỨC ----
import cv2
import numpy as np
import sounddevice as sd
import subprocess
import mmap
import os

# Spawn C gateway
gw = subprocess.Popen(['./build/bardo_gateway'], stdin=subprocess.PIPE)

# Shared memory paths
SHM_CAKKHU = '/dev/shm/bardo_cakkhu.bin'
SHM_SROTRA = '/dev/shm/bardo_srotra.bin'
SHM_HUD    = '/dev/shm/bardo_hud.bin'
SHM_VACA   = '/dev/shm/bardo_vaca.bin'
SHM_SYNC   = '/dev/shm/bardo_sync.bin'

# Camera
cap = cv2.VideoCapture(sys.argv[1] if len(sys.argv) > 1 else 0)

# Mic callback: ghi PCM thô vào shared memory
def mic_callback(indata, frames, time_info, status):
    with open(SHM_SROTRA, 'wb') as f:
        f.write(indata.tobytes())

mic_stream = sd.InputStream(samplerate=8000, channels=1, dtype='int16',
                            blocksize=512, callback=mic_callback)
mic_stream.start()

# Main loop: chỉ đọc/ghi phần cứng
while gw.poll() is None:
    ret, frame = cap.read()
    if not ret:
        continue
    resized = cv2.resize(frame, (416, 416))

    # Ghi frame camera vào shm
    with open(SHM_CAKKHU, 'wb') as f:
        f.write(resized.tobytes())

    # Đọc HUD đã render từ C
    if os.path.exists(SHM_HUD):
        with open(SHM_HUD, 'rb') as f:
            hud_bytes = f.read()
            if len(hud_bytes) == 1100 * 600 * 3:
                hud = np.frombuffer(hud_bytes, dtype=np.uint8).reshape((600, 1100, 3))
                cv2.imshow('Citta HUD', hud)

    # Đọc Vaca audio từ C và phát loa
    if os.path.exists(SHM_VACA):
        with open(SHM_VACA, 'rb') as f:
            pcm = np.frombuffer(f.read(), dtype=np.int16)
            if len(pcm) > 0:
                sd.play(pcm, samplerate=8000)

    key = cv2.waitKey(1) & 0xFF
    if key == 27:
        break
    # Pipe phím bấm vào C gateway
    if key != 255:
        gw.stdin.write(bytes([key]))
        gw.stdin.flush()

mic_stream.stop()
gw.terminate()
cv2.destroyAllWindows()
```

### 7.6 Lợi ích của kiến trúc C-First

| Tiêu chí | Kiến trúc cũ (Python xử lý) | Kiến trúc mới (C-First) |
|---|---|---|
| **Tốc độ Motion Diff** | numpy (GIL lock, Python overhead) | C thuần (SIMD vectorize tự động) |
| **Tốc độ Mel FFT** | numpy.fft (vẫn qua Python layer) | C FFTW hoặc hand-rolled FFT tĩnh |
| **Latency tổng** | ~15-30ms (Python loop + GIL) | ~1-3ms (C tight loop) |
| **Kích thước Python** | ~230 dòng (logic + bridge) | ~50 dòng (chỉ bridge) |
| **Tuân thủ Khổ Hạnh** | ⚠️ Có float, có if/else | ✅ C biên dịch tĩnh, branchless |
| **Audit Naraka** | Phải audit cả Python | Chỉ audit C (Python quá đơn giản) |
| **Crash = bằng chứng** | Python ẩn lỗi (GIL swallow) | C crash thẳng (SIGSEGV = hộc máu) |
