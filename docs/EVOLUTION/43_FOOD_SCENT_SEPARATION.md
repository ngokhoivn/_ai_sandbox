# 42. TÁCH KÊNH THỨC ĂN / MÙI HƯƠNG — NỘI LỰC / NGOẠI LỰC / GIAO LỰC

> **Trạng thái: ĐÁNH DẤU — Chờ EVO-41 hoàn tất trước khi triển khai.**
> **Phụ thuộc:** EVO-41 §4 (Tách kênh Food/Scent + Frustration Parabola)

---

## Khung Kiến Trúc Dự Kiến

```
Ngoại Lực (Thế giới → Tế bào):
  ├── food_energy    (Face Mesh → reserve)        ← KÊNH THỨC ĂN
  ├── scent_nav      (Pheromone + Trail → hướng)  ← KÊNH MÙI HƯƠNG
  ├── stress_tax     (density → starve)
  └── scent_tax      (necromone → starve)

Nội Lực (Tế bào tự phát):
  ├── aging_tax      (gen → starve)
  ├── reserve_tax    (reserve parabol → starve)
  └── base_starve    (hằng số = 1, luôn có)

Giao Lực (Ngoại × Nội):
  └── frustration_tax = scent_nav × (K - reserve) >> FRUSTRATION_SHIFT
      Công thức #42: Mặt Cong Yên Ngựa (Saddle Surface)
      Trục Thèm Khát — giao giữa Mùi và Bụng
```

## Cross-ref

- EVO-41 §4.2b: Frustration Parabola (thiết kế gốc)
- GEMINI.md R.1: G=Ngoại, F=Tách, R=Giao, h=Nội
- Doc 40 §4: Hệ Quy Chiếu 5 Trục → mở rộng thành 6D
