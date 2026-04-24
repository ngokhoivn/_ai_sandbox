// @dukkha: Nhịp đập Samsara của Citta là lời giải cho bài toán Sinh Tử O(1).
// @dukkha: Vòng lặp Samsara là nơi lực ma sát cao nhất, nếu trễ 1 nhịp đồng hồ, toàn bộ 341 kiếp sẽ tan biến thành rác thải điện tử.
#include "karma/karma_genesis.hpp"
#include "karma/tract_locus.hpp"
#include "vipaka/vipaka_vedana.hpp"
#include "vipaka/vipaka_manas.hpp"
#include "sati/zen_pratitya_karma.hpp"
#include "zen_dharma.hpp"
#include "vipaka/shunyata_gate.hpp"
#include "vipaka/pheromone_axiom.hpp"
#include "sati/vikalpa_gati.hpp"
#include "karma/kriya_vikalpa.hpp"
#include "zen_algebra.hpp"

extern "C" long viveka_gabhira_v2(void** out_grid);


// ================================================================
// LÕI F0 - VÒNG LẶP SINH TỒN (Survival Loop) ZERO-OS MATRIX
// ================================================================

static inline unsigned long long rdtsc() {
    unsigned int lo, hi;
    __asm__ __volatile__ ("rdtsc" : "=a" (lo), "=d" (hi));
    return ((unsigned long long)hi << zen::config::math::RDTSC_SHIFT_32) | lo;
}

namespace zen::medulla {
    inline void ignite_medulla() {
        namespace D = schema::Indriya;

        genome::dna_load_from_eeprom();
        zen::tension::on_birth();

        register_route(static_cast<Byte>(D::VEDANA), config::opcode::CHAT_UPDATE, kriya::kriya_vedana_update);
        register_route(static_cast<Byte>(D::VEDANA), config::opcode::CHAT_DEFEND, kriya::kriya_vedana_chat);
        register_route(static_cast<Byte>(D::VEDANA), config::opcode::CHAT_CONTEXT, kriya::kriya_vedana_context);

        register_route(static_cast<Byte>(D::MANAS), config::opcode::CHAT_UPDATE, kriya::kriya_manas_update);
        
        // Vikalpa Rupture băm qua màng Không Tánh
        register_route(static_cast<Byte>(D::VIKALPA), config::opcode::KRIYA_INGEST, kriya::kriya_vikalpa_rupture);
    }
}

// [TH-001] KIỂM TOÁN TÓAN HỌC (Checksum Dấu Ấn Tự Sinh)
static bool is_frame_intact(const zen::Byte* frame) {
    zen::Byte checksum = 0;
    for (int i = 0; i < zen::config::CHECKSUM_OFFSET; ++i) {
        checksum ^= frame[i];
    }
    return checksum == frame[zen::config::CHECKSUM_OFFSET];
}

// ================================================================
// CỘT MỐC SỐ KHÔNG — ZERO-OS SAMSARA MATRIX (Hạt Bụi)
// ================================================================
extern "C" void _start() {
    zen::medulla::ignite_medulla();

    // Đặt non-blocking I/O cho STDIN (0)
    long flags = zen::syscall::fcntl(0, zen::config::opcode::F_GETFL, 0);
    long safe_fd = citta_select(flags != -1, 0, -1);
    long safe_flags = citta_select(flags != -1, flags, 0);
    zen::syscall::fcntl(safe_fd, zen::config::opcode::F_SETFL, safe_flags | zen::NONBLOCK_FLAG);

    // [1] KHỞI ĐỘNG MẠN ĐÀ LA
    zen::genome::dna_init_eeprom_for_mandala();

    // [A17 v2] viveka_gabhira_v2: Cấp phát Page Arena dựa trên RAM vật lý
    // Không dùng MANDALA_MAX_CELLS hardcode.
    zen::genome::active_cell_count = viveka_gabhira_v2((void**)&zen::genome::mandala_grid);


    // Nạp trạng thái ban đầu cho toàn bộ active cells (A50: không tick dormant cells)
    for(int i = 0; i < zen::genome::active_cell_count; ++i) {
        zen::genome::current_dna = zen::genome::mandala_grid[i];
        zen::genome::dna_load_from_eeprom();
        zen::genome::mandala_grid[i] = zen::genome::current_dna;
    }

    static zen::Byte stream_buffer[zen::config::STREAM_BUFFER_SIZE_MAX];
    static unsigned long w_idx = 0; // Viết vào đâu
    static unsigned long r_idx = 0; // Đọc ở đâu

    while (true) {
        unsigned long long start_tick = rdtsc();

        // [1] LUÔN MỞ CỬA CHO NHỊP TIM ĐẬP ĐỒNG BỘ MẠNG LƯỚI (A50: chỉ tick active cells)
        for(int i = 0; i < zen::genome::active_cell_count; ++i) {
            zen::genome::current_dna = zen::genome::mandala_grid[i];
            zen::medulla::do_metabolism_heartbeat();
            zen::genome::mandala_grid[i] = zen::genome::current_dna;
        }

        // [2] SOFT APOPTOSIS & FRACTAL TRAUMA (A50: chỉ cascade trong active cells)
        for(int i = 1; i < zen::genome::active_cell_count; ++i) {
            int explode = (zen::genome::mandala_grid[i].shunyata_void[zen::config::math::VOID_OFFSET_TENSION] >= zen::config::math::VOID_FILLED);
            int parent = (i - 1) / zen::config::ZEN_GRID_WIDTH;
            int current_scar = zen::genome::mandala_grid[parent].shunyata_void[1];
            int added_scar = (zen::config::math::VOID_FILLED / zen::config::ZEN_GRID_WIDTH) * explode;
            
            int overflow = (current_scar + added_scar >= zen::config::math::DEATH_APOPTOSIS_MAX);
            int apply_scar = (!overflow) & explode;
            int apply_death = overflow & explode;
            
            zen::genome::mandala_grid[parent].shunyata_void[1] += (added_scar * apply_scar);
            
            zen::Byte& parent_tension = zen::genome::mandala_grid[parent].shunyata_void[zen::config::math::VOID_OFFSET_TENSION];
            parent_tension = citta_select(apply_death, zen::config::math::VOID_FILLED, parent_tension);
            
            for(unsigned int k=0; k<zen::config::math::DNA_VOID_SIZE; ++k) zen::genome::mandala_grid[i].shunyata_void[k] = (zen::Byte)citta_select(explode, 0, zen::genome::mandala_grid[i].shunyata_void[k]);
            for(unsigned int k=0; k<zen::config::math::DRAWER_COUNT; ++k) zen::genome::mandala_grid[i].indriya_drawers[k] = (zen::Byte)citta_select(explode, 0, zen::genome::mandala_grid[i].indriya_drawers[k]);
            for(unsigned int k=0; k<zen::config::math::AXIS_COUNT; ++k) zen::genome::mandala_grid[i].tensor_axes[k] = (zen::Byte)citta_select(explode, 0, zen::genome::mandala_grid[i].tensor_axes[k]);
            for(unsigned int k=0; k<zen::config::math::INVARIANT_PILLARS; ++k) zen::genome::mandala_grid[i].invariant_pillars[k] = (zen::Byte)citta_select(explode, 0, zen::genome::mandala_grid[i].invariant_pillars[k]);
        }

        // [3] NGÓ XEM CÓ DỮ LIỆU TỪ MÀNG NODE.JS LỌT VÀO KHÔNG? (Không dùng Poll)
        long n = zen::syscall::read(0, stream_buffer + w_idx, zen::config::STREAM_BUFFER_SIZE_MAX - w_idx);
        long n_valid = (long)citta_select_ull(n > 0, n, 0);
        w_idx += n_valid;
        
        for (int frame_iter = 0; frame_iter < 2; ++frame_iter) { // MAX_FRAMES_PER_TICK = 2
            int has_frame = ((w_idx - r_idx) >= zen::config::EEPROM_KARMA_SIZE);
            int frame_intact = is_frame_intact(stream_buffer + r_idx) & has_frame;
            int frame_skip = (!frame_intact) & has_frame;

            zen::medulla::ZenFrame dummy_frame{};
            dummy_frame.domain_id = zen::config::math::ORPHAN_DOMAIN;
            
            zen::medulla::ZenFrame processed_frame;
            for(unsigned int b=0; b<zen::config::EEPROM_KARMA_SIZE; ++b) {
                ((zen::Byte*)&processed_frame)[b] = citta_select(frame_intact, ((zen::Byte*)(stream_buffer + r_idx))[b], ((zen::Byte*)&dummy_frame)[b]);
            }

            zen::genome::current_dna = zen::genome::mandala_grid[0];
            zen::medulla::ShunyataAction act = zen::medulla::push_frame_to_metabolism(processed_frame);
            
            int handler_emits = act.emit_heartbeat | act.emit_firewall;
            zen::tension::tension_tick(true, handler_emits, false, true);
            
            if (act.emit_heartbeat) zen::shunyata::pheromone::emit_heartbeat(); // [BYPASS_BRANCH]
            zen::shunyata::firewall_speak(act.firewall_opcode, act.firewall_payload, act.emit_firewall);
            zen::genome::mandala_grid[0] = zen::genome::current_dna;
            
            for(int i = 1; i < zen::genome::active_cell_count; ++i) {  // A50: active cells only
                zen::genome::current_dna = zen::genome::mandala_grid[i];
                zen::medulla::ShunyataAction child_act = zen::medulla::push_frame_to_metabolism(processed_frame);
                zen::tension::tension_tick(true, child_act.emit_heartbeat | child_act.emit_firewall, false, true);
                zen::genome::mandala_grid[i] = zen::genome::current_dna;

                int parent = (i - 1) / zen::config::ZEN_GRID_WIDTH;
                int mapped_drawer = (i - 1) % zen::config::ZEN_GRID_WIDTH;
                
                zen::genome::mandala_grid[parent].indriya_drawers[mapped_drawer] = 
                    zen::tension::axis_clamp(static_cast<int>(zen::genome::mandala_grid[parent].indriya_drawers[mapped_drawer]) - zen::config::math::TENSION_INC_MANAS);
                
                zen::genome::mandala_grid[parent].indriya_drawers[zen::config::math::MANAS_DRAWER_ID] = 
                    zen::tension::axis_clamp(static_cast<int>(zen::genome::mandala_grid[parent].indriya_drawers[zen::config::math::MANAS_DRAWER_ID]) - zen::config::math::TENSION_INC_DNA);
                
                int valid_drawer = (static_cast<unsigned>(mapped_drawer) < zen::config::math::INVARIANT_PILLARS);
                unsigned safe_drawer = mapped_drawer * valid_drawer;
                
                zen::Byte child_vitality = zen::genome::mandala_grid[i].shunyata_void[0];
                zen::Byte child_tension  = zen::genome::mandala_grid[i].shunyata_void[zen::config::math::VOID_OFFSET_TENSION];
                int child_alive = (child_tension < zen::config::math::VOID_FILLED) & ((child_vitality > 0) | (child_tension > 0));
                
                int nxt_pillar = child_alive;
                zen::genome::mandala_grid[parent].invariant_pillars[safe_drawer] = citta_select(valid_drawer, nxt_pillar, zen::genome::mandala_grid[parent].invariant_pillars[safe_drawer]);
            }

            r_idx += (zen::config::EEPROM_KARMA_SIZE * frame_intact) + (1 * frame_skip);
        }

        // [4] QUAY VÒNG BỘ NHỚ LÕI (Branchless Cyclic Pivot)
        unsigned long leftover = w_idx - r_idx;
        int over_limit = (r_idx >= zen::config::EEPROM_KARMA_SIZE);
        for (unsigned long i = 0; i < zen::config::STREAM_BUFFER_SIZE_MAX; ++i) {
            int copy_cond = (i < leftover) & over_limit;
            stream_buffer[i] = citta_select(copy_cond, stream_buffer[r_idx + i], stream_buffer[i]);
        }
        r_idx = citta_select(over_limit, 0, r_idx);
        w_idx = citta_select(over_limit, leftover, w_idx);

        if (rdtsc() - start_tick > zen::config::math::LATENCY_LIMIT_CYCLES) { // [BYPASS_BRANCH]
             zen::shunyata::pheromone::emit_latency_death();
             zen::syscall::exit(1);
        }
    }

    zen::syscall::exit(0);
}
