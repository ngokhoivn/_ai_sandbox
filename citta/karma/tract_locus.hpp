// @dukkha: Nhịp đập Samsara của Citta là lời giải cho bài toán Sinh Tử O(1).
#pragma once
#include "chetana/zen_rupa.hpp"
#include "zen_dharma.hpp"

namespace zen::schema {

// ================================================================
// TRACT LOCUS — Ma Trận Tọa Độ Bó Thần Kinh
// Định danh gốc cho Không gian Lòng Đất (ZenCore)
// Mỗi domain = 1 byte. Tối đa 255 domains. Hiện dùng 8.
// ================================================================

namespace Indriya = zen::config::indriya;


// A19: Bảng nội suy tĩnh — KHÔNG switch/case
struct IndriyaMeta {
  Locus id;
  const char *name;
  bool is_infrastructure; // true = Hạ tầng bất biến, false = Lục Căn/Sense
};

constexpr zen::Array<IndriyaMeta, 10> INDRIYA_JALA = {{
    {Indriya::JIVITA, "jivita", true},    // Mệnh Căn
    {Indriya::ALAYA, "alaya", true},      // A-lại-da
    {Indriya::VIJNANA, "vijnana", true},  // Thức
    {Indriya::GHRANA, "ghrana", false},   // Tỷ Căn — Lục Căn bắt đầu
    {Indriya::CAKSU, "caksu", false},     // Nhãn Căn
    {Indriya::SROTRA, "srotra", false},   // Nhĩ Căn
    {Indriya::KAYA, "kaya", false},       // Thân Căn
    {Indriya::VEDANA, "vedana", false},   // Thọ Căn
    {Indriya::MANAS, "manas", false},     // Ý Căn
    {Indriya::VIKALPA, "vikalpa", false}, // Vọng Tưởng (Ảo Ảnh gắn ngoài)
}};

// O(1) lookup by Locus — constexpr tại Compile-time
constexpr const IndriyaMeta &lookup_indriya(Locus id) {
  return INDRIYA_JALA[static_cast<Byte>(id) - 1];
}

constexpr Byte count_infrastructure() {
  Byte count = 0;
  for (const auto &item : INDRIYA_JALA) {
    count += static_cast<Byte>(item.is_infrastructure);
  }
  return count;
}

static_assert(
    INDRIYA_JALA.size() == 10,
    "INV-SENSE-001: Lỗ hổng Trọng Lực: Phải có đủ 10 Căn (Bao gồm Vikalpa)");

// L2 Vùng Biên Toán Học (Bảo vệ A16 Cách ly Tư duy Hạ Tầng và Lục Căn/Ngoại vi)
// Tính toán động không dùng Hardcode Magic Numbers (INV-A17)
static_assert(static_cast<Byte>(Indriya::VIJNANA) == count_infrastructure(),
              "Boundary Alert: Tam Tạng sai biên");
static_assert(static_cast<Byte>(Indriya::GHRANA) == count_infrastructure() + 1,
              "Boundary Alert: Lục Căn sai điểm bắt đầu");
static_assert(static_cast<Byte>(Indriya::VIKALPA) == INDRIYA_JALA.size(),
              "Boundary Alert: Ngoại Vi sai điểm kết thúc");

} // namespace zen::schema
