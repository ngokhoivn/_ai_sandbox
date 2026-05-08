// @dukkha: Mọi vật chất đều phải có nơi để nương tựa.
#ifndef KAYA_ALAYA_CYTOPLASM_H
#define KAYA_ALAYA_CYTOPLASM_H

#ifdef __cplusplus
extern "C" {
#endif

// AlayaState giữ mọi thông tin vật lý/không gian của 1 Tế bào.
typedef struct {
  unsigned short x;
  unsigned short y;
  short mass;
  unsigned char is_pacemaker;
  unsigned char last_step;
  unsigned char radius;    // [EVO-11 §FOSSIL] Trục 9: Kích thước đơn bào (pixel)
  unsigned char reserve;
  unsigned char tension;
  unsigned char scar;
  unsigned char gen;
} AlayaState;

void kaya_alaya_init(int max_cells);
void kaya_alaya_get_coords(int cell_idx, unsigned short *x, unsigned short *y);
void kaya_alaya_set_coords(int cell_idx, unsigned short x, unsigned short y, unsigned char last_step);
unsigned char kaya_alaya_get_last_step(int cell_idx);
short kaya_alaya_get_mass(int cell_idx);
void kaya_alaya_set_mass(int cell_idx, short mass);
void kaya_alaya_set_pacemaker(int cell_idx, int is_pacemaker);
int kaya_alaya_is_pacemaker(int cell_idx);
unsigned char kaya_alaya_get_radius(int cell_idx);
void kaya_alaya_set_radius(int cell_idx, unsigned char radius);
unsigned char kaya_alaya_get_reserve(int cell_idx);
void kaya_alaya_set_reserve(int cell_idx, unsigned char reserve);
unsigned char kaya_alaya_get_tension(int cell_idx);
void kaya_alaya_set_tension(int cell_idx, unsigned char tension);
unsigned char kaya_alaya_get_scar(int cell_idx);
void kaya_alaya_set_scar(int cell_idx, unsigned char scar);
unsigned char kaya_alaya_get_gen(int cell_idx);
void kaya_alaya_set_gen(int cell_idx, unsigned char gen);
void kaya_alaya_clear_all_pacemakers(void);
void kaya_alaya_spawn_at(int cell_idx, unsigned short x, unsigned short y);
void kaya_alaya_noop_spawn_at(int cell_idx, unsigned short x, unsigned short y);
void kaya_alaya_spawn_child(int child_idx, int parent_idx);
int kaya_get_spawn_count(void);

void kaya_alaya_register(int cell_idx);
void kaya_alaya_unregister(int cell_idx);
void kaya_alaya_update_position(int cell_idx, int nx, int ny, int v_q4);
int kaya_alaya_get_density(int x, int y);

void kaya_alaya_save_matrix(int fd, int max_cells, long offset);
void kaya_alaya_load_matrix(int fd, int max_cells, long offset);

int kaya_spawn_from_shm(int max_cells);

#ifdef __cplusplus
}
#endif

#endif // KAYA_ALAYA_CYTOPLASM_H
