import sys

with open('citta/samsara_metabolism.hpp', 'r') as f:
    content = f.read()

# Thay thế 1
old_1 = """      int food_only = kaya_cakkhu_get_ojas(t6_sx, t6_sy);
      // [EVO-63 Round 23] CẮN MẶT ĐẤT: Trừ Ojas pixel khi kiến ăn
      kaya_kamma_set_grazing(i, (unsigned char)zen::matrix::grazing::GRAZING_INC);
      // ════════════════════════════════════════════════════════
      // [EVO-64] NGỘ ĐỘC CỎ (Toxic Overfeeding)
      // Ojas > TOXIC_THRESHOLD → Phần dư qua Half-Sin → XOR Tension
      // Half-Sin tạo đỉnh Bình Nguyên (plateau), XOR tạo rối loạn nhịp.
      // Ăn ít = sống. Ăn nhiều = rối loạn nhịp tim → chết.
      // ════════════════════════════════════════════════════════
      int toxic_excess = food_only - (int)zen::matrix::grazing::TOXIC_THRESHOLD;"""

new_1 = """      int food_only = kaya_cakkhu_get_ojas(t6_sx, t6_sy);
      
      // 1. Tính toán lượng Ojas sẽ hút (aortic_feed)
      int raw_ojas_feed = citta_formula_aortic_feed(
          food_only, (int)zen::matrix::topology::VOID_FILLED,
          zen::matrix::physiology::FEED_COMPRESS_SHIFT);
          
      // 2. Kẹp lượng ăn bằng giới hạn Ngộ Độc (không ăn quá khả năng tiêu hóa)
      int ojas_feed = citta_min(raw_ojas_feed, (int)zen::matrix::grazing::TOXIC_THRESHOLD);
      
      // 3. Trừ đi lượng ĐÃ ĂN từ mặt đất để bảo toàn năng lượng
      kaya_kamma_set_grazing(i, (unsigned char)ojas_feed);

      // ════════════════════════════════════════════════════════
      // [EVO-64] NGỘ ĐỘC CỎ (Toxic Overfeeding)
      // Ojas > TOXIC_THRESHOLD → Phần dư qua Half-Sin → XOR Tension
      // Half-Sin tạo đỉnh Bình Nguyên (plateau), XOR tạo rối loạn nhịp.
      // Ăn ít = sống. Ăn nhiều = rối loạn nhịp tim → chết.
      // ════════════════════════════════════════════════════════
      int toxic_excess = food_only - (int)zen::matrix::grazing::TOXIC_THRESHOLD;"""

# Thay thế 2
old_2 = """      // [EVO-13 §FOSSIL / EVO-57 §6] BƯỚC 2: MẠCH MÁU NGẦM (Aortic Feed)
      // Máu (Ojas) đổ vào Động mạch chủ, nén qua Hridaya Static để đổ vào Dạ
      // dày (Reserve).
      int ojas_feed = citta_formula_aortic_feed(
          food_only, (int)zen::matrix::topology::VOID_FILLED,
          zen::matrix::physiology::FEED_COMPRESS_SHIFT);

      // [M-11: Gen×Oja] Aging Metabolism (Chứng Chán Ăn Tuổi Già)
      // [EVO-55 P1] Hridaya Aging: Già → hấp thụ giảm theo đường cong lõm.
      // Tỷ lệ hấp thụ = (max - hridaya(gen)) / max.
      // Gen trẻ: hridaya ≈ 0 → hấp thụ ≈ 100%.
      // Gen già: hridaya → peak → hấp thụ giảm mạnh nhưng CÓ FLOOR > 0.
      int aging_absorption_loss = citta_formula_hridaya_static(
          gen, (int)zen::matrix::topology::VOID_FILLED,
          zen::matrix::physiology::GEN_FEED_PENALTY_SHIFT);
      ojas_feed = (ojas_feed * ((int)zen::matrix::topology::VOID_FILLED -
                                 aging_absorption_loss)) >>
                  zen::matrix::system::Q8_SHIFT;

      // [M-13: Oja×Ten] Quang Hợp An Thần (Photosynthesis Calming)
      // Đứng trong ánh sáng và ăn no → căng thẳng xoa dịu.
      int calm_amount =
          (ojas_feed >> zen::matrix::physiology::OJAS_CALM_SHIFT) & is_feeding;
      // [EVO-63] Ojas XOR: Sốc năng lượng hoặc Xoa dịu - ĐÃ BÃI BỎ, chuyển sang SUB
      zen::genome::dna_punish_tension(-calm_amount);

      // [EVO-13 §FOSSIL] BƯỚC 3: GHI SỔ NỢ/CÓ VÀO DẠ DÀY (Reserve Record)
      // [EVO-55] Ghi Sổ Nợ/Có
      int feed_net_gain = ojas_feed +
                          zen::matrix::physiology::METABOLISM_FEED_RATE -
                          effective_starve;
      int r_add = citta_clamp((int)reserve + feed_net_gain, 0,"""

new_2 = """      // [EVO-13 §FOSSIL / EVO-57 §6] BƯỚC 2: MẠCH MÁU NGẦM (Aortic Feed)
      // Máu (Ojas) đổ vào Động mạch chủ, nén qua Hridaya Static để đổ vào Dạ
      // dày (Reserve).
      // (ojas_feed đã được tính ở BƯỚC 1 để trừ cỏ trên mặt đất)

      // [M-11: Gen×Oja] Aging Metabolism (Chứng Chán Ăn Tuổi Già)
      // [EVO-55 P1] Hridaya Aging: Già → hấp thụ giảm theo đường cong lõm.
      // Tỷ lệ hấp thụ = (max - hridaya(gen)) / max.
      // Gen trẻ: hridaya ≈ 0 → hấp thụ ≈ 100%.
      // Gen già: hridaya → peak → hấp thụ giảm mạnh nhưng CÓ FLOOR > 0.
      int aging_absorption_loss = citta_formula_hridaya_static(
          gen, (int)zen::matrix::topology::VOID_FILLED,
          zen::matrix::physiology::GEN_FEED_PENALTY_SHIFT);
      int effective_ojas_absorbed = (ojas_feed * ((int)zen::matrix::topology::VOID_FILLED -
                                aging_absorption_loss)) >>
                  zen::matrix::system::Q8_SHIFT;

      // [M-13: Oja×Ten] Quang Hợp An Thần (Photosynthesis Calming)
      // Đứng trong ánh sáng và ăn no → căng thẳng xoa dịu.
      int calm_amount =
          (ojas_feed >> zen::matrix::physiology::OJAS_CALM_SHIFT) & is_feeding;
      // [EVO-63] Ojas XOR: Sốc năng lượng hoặc Xoa dịu - ĐÃ BÃI BỎ, chuyển sang SUB
      zen::genome::dna_punish_tension(-calm_amount);

      // [EVO-13 §FOSSIL] BƯỚC 3: GHI SỔ NỢ/CÓ VÀO DẠ DÀY (Reserve Record)
      // [EVO-66 §Pillar1] Tuyệt đối không cộng METABOLISM_FEED_RATE.
      // Năng lượng nhận = năng lượng hút từ đất (INV-CORE-127).
      int feed_net_gain = effective_ojas_absorbed - effective_starve;
      int r_add = citta_clamp((int)reserve + feed_net_gain, 0,"""

if old_1 not in content:
    print("Old 1 not found!")
    sys.exit(1)
if old_2 not in content:
    print("Old 2 not found!")
    sys.exit(1)

content = content.replace(old_1, new_1)
content = content.replace(old_2, new_2)

with open('citta/samsara_metabolism.hpp', 'w') as f:
    f.write(content)

print("Patched successfully!")
