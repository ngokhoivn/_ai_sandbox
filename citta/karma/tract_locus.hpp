// @dukkha: Nhịp đập Samsara của Citta là lời giải cho bài toán Sinh Tử O(1).
#pragma once
#include "chetana/zen_rupa.hpp"

namespace zen::schema {

    // ================================================================
    // TRACT LOCUS — Ma Trận Tọa Độ Bó Thần Kinh
    // Định danh gốc cho Không gian Lòng Đất (ZenCore)
    // Mỗi domain = 1 byte. Tối đa 255 domains. Hiện dùng 8.
    // ================================================================

    namespace Indriya {
        // ── TAM TẠNG (三藏) — Hạ Tầng Bất Biến ─────────────────────
        // Đặc tính: Cung cấp Sinh Mệnh và Ký Ức cho toàn bộ Thực Thể.
        constexpr Locus JIVITA      = 0x01;  // Mệnh Căn (जीवित) — Nhịp tim, Sinh mệnh, Vòng đời
        constexpr Locus ALAYA       = 0x02;  // A-lại-da Thức (आलय) — Tàng thức / Ký ức dài hạn
        constexpr Locus VIJNANA     = 0x03;  // Thức (विज्ञान) — Vỏ Não / Tư duy trừu tượng

        // ── LỤC CĂN (六根) — Sáu Giác Quan ─────────────────────────
        // Đặc tính: Afferent-Only (Hướng tâm). Chỉ xả Noise. Bị cấm Quyết định.
        constexpr Locus GHRANA      = 0x04;  // Tỷ Căn (घ्राण) — Khứu giác / Bầy đàn Pheromone
        constexpr Locus CAKSU       = 0x05;  // Nhãn Căn (चक्षु) — Thị giác
        constexpr Locus SROTRA      = 0x06;  // Nhĩ Căn (श्रोत्र) — Thính giác
        constexpr Locus KAYA        = 0x07;  // Thân Căn (काय) — Xúc giác / Vận động
        constexpr Locus VEDANA      = 0x08;  // Thọ Căn (वेदना) — Cảm thọ / Cảm xúc sinh lý
        constexpr Locus MANAS       = 0x09;  // Ý Căn (मनस्) — Ý chí / Phản tư / LLM
        
        // ── NGOẠI VI (ẢO ẢNH) ──────────────────────────────────
        // Vikalpa không có gốc Rễ (Không có Drawer tích luỹ riêng).
        // Nó là một Lăng Kính ảo ảnh của Node.js gắn đè lên Ý Căn (Manas).
        constexpr Locus VIKALPA     = 0x0A;  // Vọng Tưởng (विकल्प) — Phân Biệt Hình Sắc Kiến Trúc
    }

    // A19: Bảng nội suy tĩnh — KHÔNG switch/case
    struct IndriyaMeta {
        Locus id;
        const char* name;
        bool is_infrastructure;  // true = Hạ tầng bất biến, false = Lục Căn/Sense
    };

    constexpr zen::Array<IndriyaMeta, 10> INDRIYA_JALA = {{
        { Indriya::JIVITA,   "jivita",   true  },  // Mệnh Căn
        { Indriya::ALAYA,    "alaya",    true  },  // A-lại-da
        { Indriya::VIJNANA,  "vijnana",  true  },  // Thức
        { Indriya::GHRANA,   "ghrana",   false },  // Tỷ Căn — Lục Căn bắt đầu
        { Indriya::CAKSU,    "caksu",    false },  // Nhãn Căn
        { Indriya::SROTRA,   "srotra",   false },  // Nhĩ Căn
        { Indriya::KAYA,     "kaya",     false },  // Thân Căn
        { Indriya::VEDANA,   "vedana",   false },  // Thọ Căn
        { Indriya::MANAS,    "manas",    false },  // Ý Căn
        { Indriya::VIKALPA,  "vikalpa",  false },  // Vọng Tưởng (Ảo Ảnh gắn ngoài)
    }};

    // O(1) lookup by Locus — constexpr tại Compile-time
    constexpr const IndriyaMeta& lookup_indriya(Locus id) {
        return INDRIYA_JALA[static_cast<Byte>(id) - 1];
    }

    static_assert(INDRIYA_JALA.size() == 10, "INV-SENSE-001: Lỗ hổng Trọng Lực: Phải có đủ 10 Căn (Bao gồm Vikalpa)");

    // L2 Vùng Biên Toán Học (Bảo vệ A16 Cách ly Tư duy Hạ Tầng và Lục Căn/Ngoại vi)
    static_assert(static_cast<Byte>(Indriya::VIJNANA) == 0x03, "Boundary Alert: Tam Tạng kết thúc tại 0x03");
    static_assert(static_cast<Byte>(Indriya::GHRANA) == 0x04, "Boundary Alert: Lục Căn bắt đầu tại 0x04");
    static_assert(static_cast<Byte>(Indriya::VIKALPA) == 0x0A, "Boundary Alert: Ngoại Vi Ảo Ảnh kết thúc tại 0x0A");

} // namespace zen::schema
