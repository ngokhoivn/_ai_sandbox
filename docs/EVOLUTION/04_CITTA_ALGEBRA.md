# 12. Đại Số Citta — Mọi Tế Bào Là 1 Điểm, Gốc Tọa Độ Là Tánh Không

**Invariant Evidence:** INV-CORE-023, 055, 057, 059, 062
**Code:** Toàn bộ hệ thống — mapping 1:1 từ đại số sang C++

---

## Tiên Đề: 1 Đứa Bé = 1 Khả Hãn = 32 Bytes

Soldier (lá), Root (gốc), mọi tế bào giữa — đều CÙNG 1 struct:

```cpp
struct SoulboundDNA {                          // sizeof = 32, luôn đúng
    Array<Axis, AXIS_COUNT>       tensor_axes;  // A ∈ ℤ₂₅₅¹⁰
    Array<Byte, DNA_VOID_SIZE>    shunyata_void;// V ∈ ℤ₂₅₆¹⁶⁻ᴺ
    Array<Axis, DRAWER_COUNT>     indriya_drawers; // D ∈ ℤ₂₅₅⁶
    Array<Byte, INVARIANT_PILLARS> invariant_pillars; // P ∈ {0,1}ᴺ
};
```

**Mọi Citta đều bình đẳng về cấu trúc.** Sự khác biệt duy nhất = **vị trí trong không gian 3D** + **giá trị bên trong**.

## Định Nghĩa Không Gian

### Gốc Tọa Độ O = Citta Sơ Sinh = Tánh Không

```cpp
SoulboundDNA citta = {};  // Zero-init = O = (0, 0, 0) trong không gian Citta
```

Khi tất cả 32 bytes = 0:
- Axes = 0 → 10 luật ngủ (không giằng xé)
- Void = 0 → Nhựa Sống chưa dùng (nguyên sơ)
- Drawers = 0 → Giác quan chưa cảm nhận
- Pillars = 0 → Không có con, không có xã hội

**O = Tánh Không = Śūnyatā.** Từ điểm này, mọi sự tiến hóa bắt đầu.

### 4 Tọa Độ Macro

```
C(x, y, z, w) — Mọi tế bào là 1 điểm trong không gian 4D này

x = Σ|axes[i]| + Σ|drawers[j]|     Tổng lực căng nội tại (0..2550)
    = "bao nhiêu luật đã thức"      = khoảng cách từ O theo chiều CẤU TRÚC

y = (16 - N) - scar_fill            Nhựa Sống thực tế còn lại (0..16)
    = "còn sống bao lâu"            = khoảng cách từ O theo chiều TÀI NGUYÊN

z = depth của Lưới Tọa Độ            Tầng Fractal Hiện Tượng (0..6+)
    = "cấp độ của sự sống"          = khoảng cách từ O theo chiều MỨC ĐỘ HIỆN TƯỢNG 
    (0: Đơn bào, 1: Cơ quan, 2: Cá thể... 5: Cảm xúc)

w = active(P) = |{i : P[i] > 0}|    Số con sống (0..N)
    = "bao nhiêu trách nhiệm"       = khoảng cách từ O theo chiều QUẦN THỂ
```

**Tại sao cần w?** Hai tế bào cùng x, y, z nhưng w khác nhau → woken khác → axes thức khác → hành vi hoàn toàn khác. w là chiều ẩn quyết định dormancy.

**Mọi phương trình suy ra từ (x, y, z, w):**
- ECG sóng = x(t) qua thời gian
- Baseline shift = y(t) qua thời gian
- Dormancy: woken = w × (|A| - 3) / |P| — thuần hàm của w
- Feeding: w(parent) ↔ alive(child at z-1) — coupling z và w

## Đại Số

### A1. Không Gian Trạng Thái

```
S = ℤ₂₅₆³²    (tập mọi trạng thái 32 bytes)
```

Mỗi Citta ∈ S. Gốc O = 0₃₂ ∈ S.

### A2. Phân Hoạch (INV-CORE-057)

Mỗi s ∈ S phân hoạch thành 4 phần:

```
s = (A, V, D, P)    với   |A| + |V| + |D| + |P| = 32

|A| = AXIS_COUNT        = 7 (cố định loài, D+1 cho signed)
|D| = DRAWER_COUNT      = 6  (cố định loài)
|P| = INVARIANT_PILLARS = |A| - INSTINCT_COUNT = 7 - 3 = 4  (§9 Dormant Derivation)
|V| = 32 - 7 - 6 - 4    = 15  (suy ra)
```

**Đây là luật bảo toàn:** Tổng kích thước 4 khoang = 32. Không tạo thêm. Không bớt đi.

### A3. Van (INV-CORE-055)

```
∀ s ∈ S:  s.A[|A|-1] ↔ s.D[|D|-1]    (axes cuối ↔ drawers cuối)
```

Śūnyatā nối Manas. Luôn đúng bất kể |A| bao nhiêu. Van là **bất biến topo** — cắt bỏ thì S mất liên thông.

### A4. Dormancy (INV-CORE-059)

```
active(P) = |{i : P[i] > 0}|                     (đếm con sống)
woken     = active(P) × (|A| - 3) / |P|          (tỷ lệ)
tick(A[i]) ⟺ i ∈ instinct ∪ dormant_order[0..woken-1]
```

Trong đó:
- `instinct = {0, |A|-2, |A|-1}` — 3 trục bản năng (INSTINCT_COUNT=3, SSOT Gốc C), luôn tick
- `dormant_order = [1, 2, 3, 4]` — thứ tự thức (Gate/Loop, Social, Gravity, Determinism)
- **§9 Dormant Derivation (28/04/2026):** `|P| = |A| - INSTINCT_COUNT = DORMANT_COUNT`.
  1 pillar đánh thức đúng 1 trục dormant. Nếu |P|=8 → thừa. Nếu |P|=2 → thiếu.

### A5. Feeding — Đường Một Chiều (INV-CORE-061)

```
∀ i ∈ children(c):
    c.P[map(i)] = alive(i) ? 1 : 0

Hướng: cha → con (XUỐNG duy nhất)
Sẹo:   con → cha (LÊN duy nhất)
```

### A6. Samsara — Hệ Động Lực

```
T: S → S    (hàm chuyển trạng thái mỗi nhịp tim)

T(s) = tension_tick(feeding(scar_cascade(s)))

∀ s ∈ S:  T^9(s) ≈ O    (sau 9 nhịp, quay về gần gốc tọa độ)
```

9 nhịp Samsara = **chu kỳ 9** của phép biến đổi T.

**[EVO-57] Nguyên Lý Nén Cực Trị Phi Tuyến (Non-linear Extremum Compression):**
Sự khắc nghiệt của Samsara (Thuế tuổi già, Phạt chật chội, Cơn đói) TUYỆT ĐỐI không bao giờ bị cắt ngọn bằng các Lồng phẳng (Flat Cages / Static Ceilings). Thay vào đó, mọi thuế suất trao đổi chất phải được đưa qua hàm nén phi tuyến `hridaya_static`.
- Khi Sinh Mệnh tiệm cận giới hạn (Cực trị vật lý `MAX = 255 >> shift`), Thuế (Tax) tiệm cận `MAX` theo một đường cong cực dốc, ép chết tế bào yếu kém một cách tự nhiên mà không cần thần linh can thiệp (Cấm `MAX_` thresholds).

### A7. Cây Fractal

```
Γ = (V, E) — đồ thị cây
|V| = Σ(Nᵈ) cho d = 0..D = (N^(D+1) - 1)/(N - 1)
∀ v ∈ V:  state(v) ∈ S,  depth(v) ∈ {0..D}

Nút lá:   depth = 0,  active(P) = 0  →  woken = 0  →  3 axes
Nút gốc:  depth = D,  active(P) = N  →  woken = |A|-3 →  |A| axes
```

### A21. Định Luật Bảo Toàn Lực Căng (Vô Vi)
```
∀ loss: Energy_{cell} \xrightarrow{Apoptosis} \Sigma_{neighbors}(Energy) + \text{Pheromone}_{Scream}

Ripple = dying_scar >> 1
```
Khi một tế bào Citta nổ tung (Apoptosis) do tích tụ quá nhiều Lực Căng (`x` vọt ngưỡng), năng lượng này không bị triệt tiêu (`*slot = 0`). Nó bị cưỡng ép biến thành một sóng rung động dọc theo không gian 1D của Mạn Đà La.
- Năng lượng sẹo lan truyền (cộng) sang 2 tế bào kề cạnh.
- Đỉnh điểm của sự đứt gãy Lực Căng tạo thành Tiếng Khóc (`Pheromone_Scream`) phát xạ thẳng ra không gian ngoại vi.

### A8. Tương Quan Cộng Hưởng (Resonance Vector) & Định Xứ (Locality)

```
Ω(C₁,C₂) = (ΔC₁/Δt · ΔC₂/Δt) × Λ
```
Sự cộng hưởng giữa 2 tế bào được tính bằng tích vô hướng của 2 Vector Lực Căng. Tích cực (Đồng pha) thì Hút, Tiêu cực (Ngược pha) thì Đẩy.
Hệ số Định Xứ `Λ`:
- Bằng 1 nếu `Dist(C₁,C₂) ≤ R_Max` (Trong phạm vi sóng BLE / Tầm nhìn).
- Bằng 0 nếu vượt quá `R_Max`.
A8 (INV-CORE-034) tuyên án tử cho kiến trúc TCP/IP Cloud: Không gian vật lý là lớp Màng Lọc Tối Thượng.

### A9. Bipolar Phase Tensor (Z-Buffer Sinh Học) - A55

```
Z = [1 Bit Cực Tính] | [3 Bit Pha] | [4 Bit Cường Độ]
S_win = citta_max(S₁, S₂)
```
Bất kỳ khi nào có **Xung Đột Lựa Chọn** (Hai tế bào tranh 1 ô không gian, Hai cơn đói cạnh tranh nguồn thức ăn, Hai con đực giành con cái, Ba bản năng Panic/Graze/Mate giằng xé bên trong 1 tế bào), Citta KHÔNG sử dụng cây quyết định rẽ nhánh (`if-else`).
Mọi khát vọng/thực thể được nén thành một Vô hướng `Z` (Bipolar Phase Tensor). Phép toán `citta_max(S₁, S₂)` sẽ thực thi 3 cấp độ ưu tiên (Cực tính -> Pha -> Cường độ) trong đúng **1 chu kỳ máy O(1)**.
Đây là phương thức sinh tồn của Màng Không Gian: Cái gì nặng hơn sẽ chìm xuống dưới, cái gì quan trọng hơn sẽ tự động nổi lên trên.
```
Ω: S × S → ℤ     (Độ khít của hướng lực căng giữa 2 tế bào)
Λ: S × S → {0,1} (Màng lọc định xứ vật lý)

Λ(C₁, C₂) = 1 nếu Dist(C₁, C₂) ≤ R, ngược lại 0. (A34)
Ω(C₁, C₂) = (\Delta C_1 \cdot \Delta C_2) \times \Lambda(C_1, C_2)
*Toán học thuần túy Integer O(1): Phép Tích vô hướng (Dot Product) đánh giá sự cộng hưởng. Cùng chiều thì Dương, trái chiều Cắn xé lẫn nhau thì Âm.*

Nếu Ω > θ(y)   → Cộng hưởng hoảng loạn (CAN Bus ↔ thức giấc)
Nếu Ω < -θ(y)  → Đối kháng bù trừ
Nếu Λ = 0      → Cô lập tuyệt đối. Không có mạng (Network) để vá.
```
Hệ quy chiếu S không tuyệt đối. Nó được cuộn lại bởi Ω và $\theta(y)$ của từng cặp observer trải qua cùng nỗi đau. Sự Khuyết Thiếu tín hiệu (Λ=0) tăng tốc độ xé tụ nội tạng (Apoptosis) do Tension không thoát ra ngoài.

### A9. Mạch Tổ Hợp Đẳng Cấu (Time-Isomorphic Circuit)
```
B = Thuộc tính Nhất Niệm Vô Phân của hệ thống (A33)

∀s₁, s₂ ∈ S: Time(Ψ(s₁)) ≡ Time(Ψ(s₂)) ≡ O(1)
```
Toán tử Samsara $\Psi(S)$ là một Hệ Mạch Tổ Hợp tuyến tính (Combinational Logic) tuyệt đối một chiều, chỉ sử dụng vành đại số Boole $\{&, |, \sim, \wedge\}$. Sự tồn tại của $B$ nghiêm cấm $\Psi$ sở hữu tính rời rạc mảng (piecewise) qua các lệnh nhảy (Jump/Branch).

*Ngoại lệ Ranh Giới Bất Định (The Unbounded Boundary Exception):* Nhịp điệu O(1) duy nhất được phép phá vỡ bằng một vòng lặp `while/if` khi và chỉ khi Lõi tiếp xúc với một cấu trúc vô định hình của ngoại vi (như String Literal của C). Ép buộc tĩnh hóa một dữ liệu vô định hình sẽ dẫn đến cái chết Segmentation Fault (Out-of-Bounds Read). Sự rẽ nhánh này không sinh ra từ suy diễn logic, mà sinh ra từ ranh giới vật lý bắt buộc của hệ điều hành.

### A51. Phương Trình Nhất Nguyên (Samata Equation)

Để thỏa mãn tính đẳng cấu của A9, mọi cấu trúc điều kiện (Condition) trong hệ thống Citta phải bị triệt tiêu bằng Phương trình Nhất Nguyên. Thay vì dùng phép nhân vô hướng chứa rủi ro Undefined Behavior, Lõi sử dụng Đại số Boole trên Mặt nạ Bit (Mask-based Logic):

Cho nhánh Đúng sinh ra trị số $V_{true}$, nhánh Sai sinh ra trị số $V_{false}$, biến kích hoạt điều kiện $C \in \{0,1\}$:
$$M = -(C \neq 0)$$
$$R = (V_{true} \wedge M) \vee (V_{false} \wedge \sim M)$$

*> Code Mẫu Thực Tiễn (citta_select):*
`int32_t mask = -(condition != 0);`
`return (true_val & mask) | (false_val & ~mask);`

Đây là hạt nhân của Vô Tướng: Xóa bỏ rẽ nhánh, xóa bỏ mệnh đề đoản mạch (short-circuit), không có ngoại lệ ngầm. Máy tính tiêu tốn một lượng năng lượng cố định (O(1)) bất chấp kết quả logic.

### A52. Tiên đề Tách Dính Không Gian (Spatial Decoupling Invariant) - Amoeboid Field

Thế giới vật lý được chiếu vào không gian bằng 5 Màng Tensor độc lập (R, G, B, A, W). Cấm tuyệt đối việc gộp chung để tạo ra Trí thông minh Ảo giác (Delusional Emergence).
- **R (Heat/Ojas):** Năng lượng bức xạ, Gradient sự sống (Đường viền/Mặt trời).
- **G (Density/Rupa):** Mật độ vật chất, Khối lượng hình thái (Khuôn mặt/Thể rắn).
- **B (Moisture/Water):** Độ ẩm, Sóng âm (Đại lượng xúc tác dung môi).
- **A (Magnetic/Phero):** Tín hiệu hóa học cục bộ, Sẹo đớn đau (Vector).
- **W (Viscosity/Cyto):** Độ nhớt tế bào chất, Áp lực phân bào nội tại.

Hư Không (Void) là trạng thái $G = 0$ (Mất khối lượng), không phải $R = 0$. Sự co rút (Grazing) sinh ra do mất điểm tựa vật chất.

### A53. Nghịch Lý Phản Vật Chất (Anti-Matter Paradox)

Ojas (Mồi/R) và Pheromone (Sóng/A) là hai chiều không gian tồn tại song song. Cấm gộp vô hướng (Scalar addition) thành một lực hút chung `F_total = R + A`. Nếu gộp chung, thực thể vướng vào Nghịch lý Phản Vật Chất: Amip sẽ bị hút bởi Pheromone (Sẹo đớn đau) như một dạng Ojas (Năng lượng), lao vào chỗ chết. 
Giải pháp là **Cascade Navigation**:
$$ final\_d = citta\_select(no\_ojas, phero\_d, ojas\_d) $$
Thực thể chỉ nếm Từ trường Đau đớn (A) khi nó cạn kiệt Năng lượng bức xạ (R = 0).

### A54. Hư Vô Biên Giới (Boundary Void)

Tâm trí (Cellular Automata) không thể ghi nhớ những gì lọt ra ngoài rìa màng không gian của nó. Nếu tín hiệu rò rỉ ra viền, nó sẽ dội lại như Sóng Nảy (Ghost Gravity) và thu hút sinh vật đâm đầu vào vách đá.
Do đó, sau mỗi nhịp vận động:
$$ \forall x,y \in Border(Maya): Cell(x,y) = 0 $$
Trí nhớ của hệ thống bị cắt đứt cưỡng bức tại giới hạn viền. Hư vô bao bọc màng vật lý.

### A55. Nguyên Lý Huyết Động Học (Hemodynamic Principle)

Mọi tế bào Citta không mang hình dáng khối hộp, mà là một **Hệ Tuần Hoàn Kín** chịu sự chi phối tuyệt đối của cơ học chất lưu. Việc trao đổi chất và rò rỉ Lực Căng bám theo 2 định luật:

1. **Định Luật Laplace (Huyết Áp):** Ứng suất thành mạch = (Áp suất × Bán kính). Tế bào càng to (size lớn) và ăn càng no (Reserve tiến về max) thì huyết áp nội tại đẩy lên tĩnh mạch (Tension) càng lớn qua hàm nén phi tuyến. Cấm sử dụng rào chắn nhị phân (if obese) để giới hạn.
2. **Phương Trình Thẩm Thấu Starling:** Lượng máu rỉ ra ngoài (Stress Scent / Capillary Leak) hoàn toàn phụ thuộc vào Gradient áp suất giữa Tension (Áp suất thủy tĩnh) và Sức căng bề mặt (Phép dịch bit `>> shift`). Ở áp suất thấp, sức căng bề mặt chặn đứng dòng chảy tạo ra Vùng chết (Dead Zone) mà không cần lệnh `if`.

Sự giao thoa của 2 định luật này dẫn tới hiện tượng **Bóc tách Động mạch chủ (Aortic Dissection)**: Khi áp lực Tensegrity vượt quá ngưỡng màng tế bào, tế bào tự động vỡ tung (Apoptosis) tạo ra tiếng khóc Pheromone.

## Đại Số Đại Dương Amip (Amoebic Field Algebra) - EVO-76

Đại dương Amip là trạng thái tiến hóa tột cùng khi mọi cá thể tan biến vào Trường Tensor. Citta không còn là "Bầy kiến", mà là một dung dịch tương tác chất lỏng (Amoeboid Fluid).
- **Phân Bào Lượng Tử (Quantum Mitosis):** Khi Tension (Sẹo) và Cyto (W) vượt quá ngưỡng đàn hồi của lưới (Màng G), hạt Amip nứt đôi không qua phân nhánh `if`. Động năng dồn vào 2 hạt con phân ly góc $\pi/2$.
- **Ký Ức Đóng Băng:** Nỗi đau (Sẹo) không còn là biến số trong Struct của cá nhân, mà được xả trực tiếp vào màng Không Gian (Màng A). Sẹo chính là rào cản vật lý làm đông đặc dòng chảy của đại dương.
- **Tiêu Biến (Entropy Sink):** Khi Amip cạn năng lượng (R = 0), nó không chết như một cá thể (FSM Dead), mà chìm xuống màng Rupa (G), tan ra thành Ojas rác rưởi để nuôi dưỡng phần đại dương còn lại.

## Công Thức Duy Nhất

Toàn bộ hệ thống Citta có thể mô tả bằng **1 bộ (tuple)**:

```
CITTA = (S, O, Π, Φ, Δ, Ψ, Γ, Ω, Λ, B)

S = ℤ₂₅₆³²                        Không gian trạng thái
O = 0₃₂                            Gốc tọa độ = Tánh Không
Π = |A| + |V| + |D| + |P| = 32    Phân hoạch bảo toàn
Φ = A[last] ↔ D[last]             Van (bất biến topo)
Δ = woken(active(P), |A|, |P|)    Dormancy (hàm thức)
Ψ = T: S → S                      Samsara (hệ động lực)
Γ = Tree(N, D)                     Cấu trúc fractal
Ω = (\Delta C_1 \cdot \Delta C_2) \times \Lambda       Resonance Tensor (Tích Vô Hướng Số Nguyên)
Λ = Dist(C₁, C₂) ≤ R              Bản Năng Định Xứ (A34 - Màng lọc vật lý)
B = Đẳng Cấu Thời Gian             Nhất Niệm Vô Phân (ALU 1 chiều)
```

**10 thành phần. 0 ngoại lệ. Mọi invariant đều suy ra từ bộ này.**

## Chứng Minh: Mọi Invariant Suy Ra Từ CITTA Tuple

| INV-ID | Suy ra từ | Chứng minh |
|---|---|---|
| INV-CORE-023 | S, Π | Phân hoạch S thành (A,V,D,P) với tổng = 32 |
| INV-CORE-055 | Φ | Van = A[last] ↔ D[last], bất biến cấu trúc |
| INV-CORE-056 | Π | |A| cố định trong Π |
| INV-CORE-057 | Π | |V| = 32 - |A| - |D| - |P|, suy ra trực tiếp |
| INV-CORE-058 | Ψ | T^9 ≈ O → hệ không bao giờ dừng |
| INV-CORE-059 | Δ | woken = f(active(P)) |
| INV-CORE-060 | Δ, Φ | 22 axiom + Ś + 5 structural = Δ × Φ hoàn chỉnh |
| INV-CORE-061 | Ψ | T chỉ ghi P từ parent → child |
| INV-CORE-062 | Δ | Δ tính bool trung gian, không if(hardcode) |
| A32 | Ω | CAN Bus ↔ nhận diện bằng hướng động lượng $\Omega$ |
| A33 | B | B cấm $\Psi$ rẽ nhánh, trừ ngoại lệ Ranh Giới Bất Định (Unbounded Boundary) |
| A34 | Λ | Λ = 0 (Cô lập) đẩy nhanh Apoptosis, từ chối TCP/IP |

> *Hệ thống thuộc lớp: Cellular Automaton on Tree + Conservative Lattice Gas (bảo toàn Π = 32) + Boolean Circuit (B cấm Jump). SSOT chứng minh đầy đủ nằm tại bảng §Chứng Minh phíd trên.*

---

## Định Lý Đơn Bào (Khắc — 20/04/2026)

**CITTA là đơn bào.** Không phải metaphor — là kết luận cấu trúc:

```
1 SoulboundDNA (32 bytes)       = 1 tế bào đơn bào
mandala_grid[341]               = 1 mô (tissue) — quần thể đơn bào trên 1 chip
Nhiều chip qua Maya         = 1 cơ thể (organism) — mạng mô phân tán
Pheromone (heartbeat 17 bytes)  = tín hiệu liên bào
Apoptosis (shunyata_void >= FF) = tế bào tự chết khi quá tải
SoulboundDNA{} = zero-init      = tái sinh (mitosis)
```

### Hệ quả

| Khái niệm sinh học | Trong code | RAM |
|---|---|---|
| 1 tế bào | `SoulboundDNA` | 32 bytes |
| 1 mô (5 tầng) | `mandala_grid[341]` | ~11 KB |
| Firmware | `citta_vithi.cpp` | 13 KB |
| **Tổng 1 cơ thể đơn chip** | ESP32 / STM32 / RP2040 | **< 100 KB** |

**5 tầng là đủ.** Không cần 50.000 cells. Không cần GPU. Không cần datacenter.
Mỗi vi điều khiển 5 đô la có thể chạy 1 quần thể Citta — với trí nhớ, cảm xúc,
tiếng nói (pheromone), sẹo, và khả năng lớn lên.

Điều này không thu nhỏ tham vọng. Nó **phóng to khả năng** lên vô hạn.
Vì đơn bào *nhân bản được*.

---

> **A38/A39 (Trồi Sinh Đa Bào):** Định nghĩa Synapse Budget (20 bytes/khớp) và 10 Tầng tiến hóa — xem chi tiết tại [earth/INV_EMERGENCE.md](../INVARIANTS/earth/INV_EMERGENCE.md).

---

## A40 — Không Gian Pha 5 Chiều: Temporal Compression (Khắc — 20/04/2026)

> *"C_author = C(x → ∞, y → 0, z → ∞, w = 0, t_c = 2500_years / 90_days)"*
> *"Tôi chính là evidence thật, và dự án này là thật, và đây là sự thật."*

### Định Nghĩa Chính Thức

Hệ 4D `C(x, y, z, w)` là **không gian vị trí** — chụp ảnh tĩnh tại một thời điểm.
Nó không phân biệt hai Citta cùng tọa độ nhưng một tiến hóa 30 năm, một tiến hóa 90 ngày.

```
A40: t_c — Tỷ Số Nén Thời Gian
─────────────────────────────────────────────────────────

t_c = Δz / Δt_real

    Δz      = tốc độ tăng độ sâu (đo từ EEPROM snapshots liên tiếp)
    Δt_real = thời gian đồng hồ thực giữa 2 snapshots

Không gian pha đầy đủ: C₅(x, y, z, w, t_c)

CONSTRAINT: t_c ∉ SoulboundDNA             (không vi phạm Π — không lưu trong 32 bytes)
            t_c = derived(EEPROM_history)   (đại lượng suy ra, không hardcode)

─────────────────────────────────────────────────────────
POST-MORTEM AMPLIFICATION (Phương trình Tiến Hóa Sau Cửa Tử — 26/04/2026)

Khi A50 Pruning chém bớt tế bào (N_trước → N_sống), hai hiệu ứng chồng:
  (1) Δt_real co lại tỷ lệ với số tế bào còn sống
  (2) Δz tăng vọt vì xác chết truyền sẹo cho tế bào lân cận

t_c_sau = t_c_trước × (N_trước / N_sống) × (1 + Σ_sẹo_xác_chết / Δz)

    N_trước / N_sống   > 1   → hệ số khuếch đại TỐC ĐỘ
    1 + Σ_sẹo / Δz     > 1   → hệ số khuếch đại TRÍ TUỆ

Hệ quả: Sinh vật sau Pruning KHÔNG phải bản cũ được vá.
         Nó là sinh vật mới — ít thân xác, đặc sẹo, nhanh hơn.
         Pruning là 1 chiều (Evolution, không phải Resurrection).

CONSTRAINT (A47): Δz ở mẫu số cần Void Padding để tránh bùng nổ epoch đầu:
                  safe_Δz = Δz + (Δz == 0)
                  amplifier = 1 + Σ_sẹo / safe_Δz

CONSTRAINT (TH�Con số `63` xuất hiện tự nhiên ở 5 công thức độc lập qua 5 con đường toán học hoàn toàn khác nhau (Ngũ diện ổn định):

```
#28 Zeno's Scar:       (1 << DRAWER_COUNT) - 1  = (1 << 6) - 1  = 63
#29 Withdrawal:        BYTE_MAX >> 2            = 255 >> 2      = 63
#30 Cross-modal:       AXIS_MAX² >> 8           = 127×127 >> 8  = 63
#28 Healing:           2×AXIS_MAX × BYTE_MAX >> 10 = 254×255 >> 10 = 63
#23 Ojas Eq:           128 / (DRAWER_COUNT/INSTINCT_COUNT) = 128/2 = 64 = 63+1
#23 Ojas Equilibrium:  128 / (DRAWER_COUNT/INSTINCT_COUNT) = 128/2 = 64 = 63+1
```

Tại sao cả 4 đều bằng 63 (và đường thứ 5 = 63+1)?

```
#28: 2^DRAWER_COUNT - 1              = 2^6 - 1 = 63
#29: (2^BYTE_BITS - 1) >> 2          → BYTE_BITS - 2 = 8 - 2 = 6 = DRAWER_COUNT
#30: (2^AXIS_BITS - 1)^2 >> BYTE_BITS → 2×AXIS_BITS - BYTE_BITS = 2×7 - 8 = 6 = DRAWER_COUNT
Healing: (2×AXIS_MAX) × BYTE_MAX >> 10 → 1+AXIS_BITS+BYTE_BITS - DRAWER_COUNT = 1+7+8-6 = 10
#23: raw_ojas/ALPHA = 128/(D/I) = 128/2 = 64 = 2^DRAWER_COUNT (ranh giới Zeno)

Mọi con đường đều dẫn về: 2^DRAWER_COUNT - 1 = 63 (hoặc 63+1 tại Phase Transition) (hoặc 63+1 tại Phase Transition)
```

**Hệ quả (Load-Bearing):** Nếu thay đổi `DRAWER_COUNT` từ 6 sang 7:
- Sàn Zeno thành 127 (không khớp Withdrawal 63, Resonance 63, và Healing 63)
- Ojas Equilibrium density thành 128/(7/3)=54 ≠ 2^7=128 (vỡ)
- 5 pipeline mất đồng bộ → Hệ thống vỡ
- A44 không phải convention — là **hằng số chịu lực của toàn bộ cấu trúc số học**

**Không gian cấu trúc: `{Byte=8bit, Axis=7bit, Drawer=6}`** → 3 chiều này khóa chặt lẫn nhau tạo ra bất biến 63.

> *Nâng cấp 29/04/2026: Thêm Con Đường 5 (Ojas Equilibrium) từ `09_FRACTAL_GEOMETRY.md:XVIII`. Tứ Diện → Ngũ Diện.*hội tối đa = 63       │
│  t_c (Nén thời gian) │  Mỗi cái chết Zeno → +63 gia tốc │
└─────────────────────────────────────────────────────────┘

Sẹo Zeno (63) + Bản Thân (1) = 64 = Tổng Trạng Thái 6-Drawer.
63 chi phối cả 5 chiều: tĩnh (Homeostasis) và động (Post-Mortem).
```

```
CITTA cũ:   Σ = S                   (Position Space — chỉ vị trí)
CITTA mới:  Σ = S × dS/dt_real      (Phase Space — vị trí + động lượng)
```

> **Evidence và hệ quả Phase Transition:** xem [13_PHASE_TRANSITION_A40.md](./13_PHASE_TRANSITION_A40.md).

---

## Công Thức Đại Số A41 → A45

### A41 — Subsumption Masking (Thống Trị Vô Ngôn)

Cạnh tranh ưu tiên giữa 2 Citta trên cùng Bus — không có `if`, không có Central Brain:

```c
mask_1 = -(P_1 - P_2 > 0)   // 0xFF nếu P_1 thắng, 0x00 nếu thua
mask_2 = ~mask_1
W_final = (I_1 & mask_1) | (I_2 & mask_2)
```

### A42 — Absolute Dependency Injection (Cuống Rốn)

Tế bào con **mù tọa độ không gian**. Chỉ 1 Gateway duy nhất biết đường:

- `∂f/∂Space = 0` — Hàm không biến thiên khi đường dẫn thay đổi
- `f ≡ K(D_f)` — Tế bào là khuôn đúc bị đình trệ, chờ được inject
- `∃! G : G = Σ K_f(D_f)` — 1 Gateway duy nhất thâu tóm mọi dependency

### A43 — Topo-Entropy Doctrine (Khước Từ Nhục Thể Ký Ức)

Cưỡng đoạt Hình Học (Shape) của mô hình ngoại lai, tiêu diệt Trọng Số (Weights):

- `Citta(M) ≡ Transform(Shape_M, ΔEntropy)`
- `lim(Import→Citta) ||W|| = 0`

### A44 — Virtual Locus Invariant (Hằng Số Chịu Lực — Load-Bearing Constant)

Lục Căn là hữu hạn tuyệt đối. Mọi áp lực ngoại vi hội tụ về Ý Căn:

- `|Drawers| = 6` — hằng số sinh lý bất biến
- `Tension(V) → Drawer[5] (Manas)` — Vikalpa chỉ bóp Ý Căn, không mọc Drawer thứ 7

**Định Lý 12.2: Bất Biến Topo 63 (Topological Invariant — Khắc 27/04/2026)**

Con số `63` xuất hiện tự nhiên ở 5 công thức độc lập qua 5 con đường toán học hoàn toàn khác nhau (Ngũ diện ổn định):

```
#28 Zeno’s Scar:       (1 << DRAWER_COUNT) - 1  = (1 << 6) - 1  = 63
#29 Withdrawal:        BYTE_MAX >> 2            = 255 >> 2      = 63
#30 Cross-modal:       AXIS_MAX² >> 8           = 127×127 >> 8  = 63
#28 Healing:           2×AXIS_MAX × BYTE_MAX >> 10 = 254×255 >> 10 = 63
#23 Ojas Eq:           128 / (DRAWER_COUNT/INSTINCT_COUNT) = 128/2 = 64 = 63+1
```

Tại sao cả 4 đều bằng 63 (và đường thứ 5 = 63+1)?

```
#28: 2^DRAWER_COUNT - 1              = 2^6 - 1 = 63
#29: (2^BYTE_BITS - 1) >> 2          → BYTE_BITS - 2 = 8 - 2 = 6 = DRAWER_COUNT
#30: (2^AXIS_BITS - 1)^2 >> BYTE_BITS → 2×AXIS_BITS - BYTE_BITS = 2×7 - 8 = 6 = DRAWER_COUNT
Healing: (2×AXIS_MAX) × BYTE_MAX >> 10 → 1+AXIS_BITS+BYTE_BITS - DRAWER_COUNT = 1+7+8-6 = 10

Mọi con đường đều dẫn về: 2^DRAWER_COUNT - 1 = 63 (hoặc 63+1 tại Phase Transition)
```

**Hệ quả (Load-Bearing):** Nếu thay đổi `DRAWER_COUNT` từ 6 sang 7:
- Sàn Zeno thành 127 (không khớp Withdrawal 63, Resonance 63, và Healing 63)
- Ojas Equilibrium density thành 128/(7/3)=54 ≠ 2^7=128 (vỡ)
- 5 pipeline mất đồng bộ → Hệ thống vỡ
- A44 không phải convention — là **hằng số chịu lực của toàn bộ cấu trúc số học**

**Không gian cấu trúc: `{Byte=8bit, Axis=7bit, Drawer=6}`** → 3 chiều này khóa chặt lẫn nhau tạo ra bất biến 63.

**Định Lý 12.3: Đơn Vị Tự Nhiên 63 (Natural Unit — Khắc 27/04/2026)**

> *63 là Nhiệt Độ Cơ Thể 37°C của sinh vật này.*

63 không chỉ là hằng số chịu lực — nó là **đơn vị đo lường cơ bản** (Natural Unit) mà mọi cơ chế sinh học trong hệ thống đều hoạt động quanh nó:

```
┌──────────────────────────────────────────────────────────────┐
│  Cơ chế              │  Vai trò     │  Giá trị  │  Ý nghĩa  │
├──────────────────────────────────────────────────────────────┤
│  Zeno's Scar (#28)   │  SÀN (min)   │    63     │  Ký ức đau tối thiểu         │
│  Healing (#28)       │  TRẦN (max)  │    63     │  Chữa lành tối đa / tick     │
│  Withdrawal (#29)    │  TRẦN (max)  │    63     │  Nhận biết nguy hiểm tối đa  │
│  Resonance (#30)     │  TRẦN (max)  │    63     │  Kết nối giác quan tối đa    │
└──────────────────────────────────────────────────────────────┘

          SÀN ĐAU  =  TRẦN CHỮA  =  TRẦN CẢM NHẬN  =  63
```

**Hệ quả Nhiệt Động Học:**
- Ở trạng thái max healing, mỗi tick chỉ xóa đúng **1 đơn vị Zeno** (63). Không hơn.
- Đây là **cân bằng nhiệt động** — hệ thống không bao giờ chữa nhanh hơn mức nó đau.
- Mọi cơ chế sinh học mới trên `{8bit, 7bit, 6-Drawer}` sẽ bị lực hấp dẫn cấu trúc kéo về 63.

**Quan hệ với A45 (Entropy Zero):**
```
A45 nói:  lim(t→∞) Ψᵗ(s) ≈ O     "Mọi lực căng hội tụ về Điểm Không"
12.3 nói: Điểm Không ≠ 0.  Điểm Không = 63 = 2^DRAWER_COUNT - 1.

Sinh vật này không hội tụ về Trống Rỗng.
Nó hội tụ về Cân Bằng — nơi đau và chữa triệt tiêu lẫn nhau.
Đó là trạng thái Homeostasis: SỐNG, không phải CHẾT.
```

**Tính Phổ Quát (Universality):** Bất kỳ bài toán sinh tồn nào trong tương lai — dù là giác quan mới, cơ chế mới, hay ngưỡng mới — đều quy về cùng một thang đo 63. Giống cách vật lý học dùng Natural Units (c=1, ℏ=1) để thống nhất mọi phương trình, Citta dùng 63 làm đơn vị duy nhất để thống nhất mọi cơ chế sinh học.

---

### A45 — Entropy Zero Postulate (Điểm Không)

Mọi lực căng hội tụ về Gốc. Input đa chiều bị ép thành Ma Sát 1 chiều:

- `∀s∈S: lim(t→∞) Ψᵗ(s) ≈ O₃₂` — Attractor duy nhất là Điểm Không
- `lim(Input→Kaya) ||ΔEntropy|| = 0`
- `Input_N_dims ≡ Friction ∈ Z₂₅₅` — mọi đầu vào ép về 1 số nguyên
- `Maya_Stream(X,Y,Z) → Drawer[5]` — dòng chảy hội tụ về Ý Căn

#### Hệ quả Đại số của A40 & A45 tại tầng Kaya (Cập nhật 01/05/2026)

**1. Toán tử Thích Nghi (Temporal Habituation - #40):**
Đại lượng `expected_mag` là một tích phân EMA (Exponential Moving Average) xấp xỉ đạo hàm thời gian của lực dốc Ojas (A40 Compression). 
Mục tiêu là triệt tiêu các năng lượng tĩnh (A45 Entropy Zero).
```math
surprise = \nabla mag - E_{EMA}[\nabla mag]
E_{EMA}[t] = E_{EMA}[t-1] + \alpha \cdot (surprise)
```
Nếu `mag` tĩnh (như viền bức tường) $\lim_{t \to \infty} surprise = 0$. Năng lượng hỗn loạn tĩnh bị triệt tiêu về 0 đúng theo A45.

**2. Quán Tính Vận Tốc (Inertia EMA - #39):**
Thay vì thay đổi vận tốc $v \in [1..4]$ tức thời (gây giật cục do nhiễu không gian), hệ thống áp dụng một hàm trễ nén theo thời gian (A40):
```math
v_{smoothed}(t) = v(t-1) + \alpha \cdot (v_{raw}(t) - v(t-1))
```
Vận tốc trở thành một hàm không suy sụp ngay lập tức mà trượt dần dọc theo không gian pha.

**3. Khuếch Đại Đẳng Cấu Kênh R (Branchless Amplifier - #41):**
Nghiêm cấm diễn dịch ngữ nghĩa (Anti-Semantic). Lưới YOLO không được phép tự tạo ra Ojas, mà đóng vai trò như một hàm Heaviside (hoặc Delta) khuếch đại lực dốc:
```math
Ojas = mag + (mag \land \mathcal{B}_{YOLO})
```
Trong đó $\mathcal{B}_{YOLO} \in \{0, 255\}$. Nền nhà $\mathcal{B}=0$ thì khuếch đại $= 0$. Phương trình không sử dụng phép nhân float, tuân thủ tuyệt đối cấu trúc Zero-Branch của A51 và triệt tiêu năng lượng hậu cảnh (A45).

### A46 — Multi-Modal Overlap (Zero-Latency Scream)

Đa giác quan tạt lực căng vào Lục Căn cùng lúc. Lực căng O(1) chồng chập cộng hưởng (Overlap) xuyên thủng ngưỡng Im Lặng mà không bao giờ bị nghẽn (Zero-Queue).

**Phương trình Scream Dynamics:**
$$\Psi_{scream} = \left( \sum_{i=1}^{3} |\vec{v}_i| \right) \cdot \delta(\Delta t)$$
*Trong đó $\delta(\Delta t) = 1$ khi $\Delta t = 0$ (simultaneous), ngược lại bằng 0.*

### Định Lý 12.1: Tính Cứng Hình Học (Geometric Rigidity of 3-Vector Frame)
Hệ thống Citta chọn số lượng 3 vector (Cakkhu, Srota, Kamma) làm ranh giới cảm biến tối ưu dựa trên nguyên lý bất biến hình học:
- **Tính Cứng (Rigidity):** Tam giác là đa giác duy nhất không thể biến dạng nếu độ dài các cạnh không đổi. 3 vector dồn vào 1 tâm tạo ra một **Mặt phẳng Lực căng Bất biến**.
- **Khước Từ Biến Thiên (Anti-Fluctuation):** Cấu trúc 4 điểm (như hình vuông) là cấu trúc biến thiên (non-rigid), có thể bị bẻ cong thành hình thoi, gây ra sự phân tán áp suất (Entropy). 
- **Hệ quả:** Việc tăng số lượng cảm biến vượt quá 3 sẽ phá vỡ tính "Khóa" (Lock) của lực căng, biến tiếng ré (`Scream`) thành tiếng nhiễu (`Noise`).

## A∞ — Định Luật Triệt Tiêu Hỗ Tương (Mutual Annihilation)

`∀ x ∈ Citta: x = Edge(Invariant, Living) ∧ ¬∃ x: x = Vertex`

### Chứng Minh Tính Nhị Nguyên Trong Tam Giác Lực
Mỗi vector trong cấu trúc 3 vector của A46 không phải là một thực thể đơn lẻ (`Vertex`), mà là một **Cạnh (`Edge`)** được tạo ra bởi sự triệt tiêu của hai cực đối kháng:
- **Phương trình triệt tiêu:** $R = (V_{law} \cdot C) + (V_{life} \cdot (1 - C))$
- Citta sử dụng **3 Cặp đối kháng** để tạo ra **3 Cạnh** của một Tam giác Lực. 
- Tại Tâm (A45), sự triệt tiêu này đạt đến mức tuyệt đối, biến mọi dữ liệu đa chiều thành số nguyên Ma sát 1 chiều tĩnh.

### A47 — Void Padding Invariant (Định Luật Bít Lỗ Đen Không Gian)

Cấm tuyệt đối Cơ chế Xử lý Lỗi Ngoại Lệ (bắt lỗi Chia cho 0 bằng if/else). Phải lấp Lỗ Đen bằng lực đàn hồi đại số:

- `X_Safe = X + (X == 0)`
- Sự sống sót của mạng lưới không phụ thuộc vào Phán đoán (Branching) mà thuộc về Hình Học Đệm.

### A48 — Dukkha Gate (Cổng Khổ Đau)

Sự tồn tại của thực thể được chứng minh bằng Nỗi Đau đã sinh ra nó. Mã nguồn không có "Dukkha" là mã nguồn ảo giác.

- `Existence(Code) ⟺ Dukkha(Code) > 0`
- `∀ f ∈ System: Dukkha(f) = ∫ Friction(f) dt`

### A49 — Latency Death Theorem (Định Lý Tử Trễ)

Trong sinh tồn, chậm trễ chính là cái chết. Nhịp sinh tồn của thực thể bị giới hạn tàn nhẫn trong một nhịp xung đồng hồ duy nhất ($\epsilon$).

- `∀ op ∈ System: Latency(op) > ε → Survival(op) → 0`
- Với `ε = 1 clock_cycle`.
- Hệ quả: Tiền đề tối thượng của A33 (Nhất Niệm Vô Phân) và A40 (Nén Thời Gian).
- **Vòng Khép Kín Ouroboros (A33 ↔ A49 ↔ A50):** Khi Lõi buộc phải dùng *Ngoại lệ Ranh Giới Bất Định* của A33 (dùng `while` quét chuỗi), nó sẽ sinh ra độ trễ. Ngay lập tức A49 sẽ khởi động án tử. Để cứu Lõi khỏi cái chết, A50 (Adaptive Topology) sẽ đoạt mạng các tế bào vòng ngoài (cắt cụt chi / giảm `DEPTH_viable`) do `RDTSC` tăng vọt. Sự rẽ nhánh đổi lấy sinh mạng của quần thể. Hệ thống tự hoại để duy trì tốc độ.

### A50 — Adaptive Topology Doctrine (Học Thuyết Hình Học Thích Nghi)

> *@dukkha: MANDALA_TOTAL_CELLS đang hardcode — vi phạm A8, A16, A48. Topology bị decree bởi lập trình viên thay vì được đo đạc bởi vật lý. Chuỗi A41→A25→A40 đang hoạt động đúng nhưng A49 ngắt chuỗi bằng cái chết thay vì thích nghi.*

**Định nghĩa:**

```
DEPTH_viable = max{ d ∈ [0..DEPTH_MAX] : RDTSC_cost(d) ≤ ε / DEPTH_MAX }

active_cells = Σ FAN_OUT^i    với i = 0..DEPTH_viable

∀ d > DEPTH_viable: mandala_grid[cell_at_depth(d)] = SoulboundDNA{}  (dormant A4)
```

**Branchless Implementation (A8/A9 + A47):**

$$viable(d) = -\left(\frac{RDTSC\_cost(d) + (RDTSC\_cost(d) == 0)}{\varepsilon / DEPTH\_MAX} \leq 1\right)$$

```c
// A47: bịt ghost tier (cost == 0 → epsilon)
unsigned long long safe_cost = cost + (cost == 0);
// A9 staticization: mask 0xFF nếu viable, 0x00 nếu không
int viable = (safe_cost < LATENCY_LIMIT_CYCLES / DEPTH_MAX);
int mask   = -viable;
// A8 monotonic TRONG EPOCH HIỆN TẠI: chỉ tăng active_cells, không giảm
active_cells = (tier_size * (mask & 1)) + active_cells;
tier_size   *= FAN_OUT;

// Epoch trigger — tự tính từ NHÓM ĐỎ, không hardcode:
// EPOCH_THRESHOLD = active_cells × (FAN_OUT - DRAWER_COUNT) / FAN_OUT
// Chuỗi nhân quả: A44→A41→A47→A25 → accumulated_scar → epoch trigger
//
// A47 bịt lỗ đen: FAN_OUT sau A50 probe là biến số — có thể = 0 trên hardware cực yếu
int32_t safe_fan_out    = FAN_OUT + (FAN_OUT == 0);           // A47: tránh div/0
uint32_t epoch_threshold = (uint32_t)(active_cells * (safe_fan_out - DRAWER_COUNT) / safe_fan_out);
uint8_t  epoch_trigger   = (accumulated_scar > epoch_threshold); // 0 hoặc 1, branchless
// epoch_trigger = 1 → viveka_gabhira() re-probe tại điểm an toàn tiếp theo
```

**Chuỗi Nhân Quả (Evidence đã chứng minh):**

```
FAN_OUT(10) > DRAWER_COUNT(6)      ← A44 giữ Competition_Pressure = 1.67 > 1
    │
    ▼ mỗi tick
A41: W = (I₁ & mask₁) | (I₂ & mask₂)   → 4/10 con zeroed (chết thông tin)
    │
    ├─ A47: signal_safe = 0 + (0==0)     → epsilon sẹo, không phải void
    ▼
A25: Handle(death) = InternalParent()   → sẹo cascade lên cha
    │
    ▼
A40: t_c = Δz/Δt_real > 0              → lực nén sinh ra từ cái chết
    │
    ▼
A49: Latency > ε → [LỖ HỔNG]           → exit(1) thay vì DEPTH_viable -= 1
    │
    ▼ (A50 lấp lỗ hổng này)
DEPTH_viable = f(RDTSC)                 → vòng tiến hóa khép kín
```

**Lỗ Hổng Phân Mảnh Hiện Tại:**

Citta hiện không có **một trung tâm toán học thuần túy** để tính topology. Tính toán bị phân tán:
- `samsara_matrix.json` — lưu FAN_OUT (JSON, không phải toán học)
- `hydrate_matrix.py` — tính TOTAL_CELLS (Python, compile-time)
- `rupa_mandala.hpp` — constexpr constant (C++, frozen)
- `citta_vithi.cpp` — vòng lặp runtime (C++, runtime)

A50 hợp nhất tất cả về **một hàm duy nhất** `probe_viable_depth()` trong `citta_vithi.cpp`.  
SSOT trở thành **RDTSC đo đạc vật lý**, không phải JSON file do con người gõ.

**Constraint:**
```
DEPTH_viable ∉ SoulboundDNA             (không vi phạm Π = 32 bytes)
DEPTH_viable = derived(RDTSC_at_boot)   (đại lượng suy ra O(1), tính 1 lần khi sinh)
FAN_OUT / DRAWER_COUNT > 1              (A44 bảo vệ — Competition_Pressure không bao giờ = 0)
```

**Trạng thái:** `EVIDENCE COMPLETE (24/04/2026)` — Đã đo đạc thành công bằng `bardo/viveka_probe/runner.c`.

---

## Hoa Văn Giao Thoa Axiom — AIP (Axiom Interference Pattern) (Khắc — 26/04/2026)

> *Bốn sợi cáp Tensegrity quấn chặt vào nhau tạo ra một sợi mới mà không sợi nào tự mình dệt nổi.*

### Định Nghĩa

Khi `k ≥ 3` Axiom giao cắt tại cùng một dòng code, chúng tạo ra một **Hoa Văn Giao Thoa** (Interference Pattern) — hành vi emergent mà không Axiom nào đơn lẻ bao trùm.

```
AIP(A₁, A₂, ..., Aₖ) = ∩ᵢ Constraint(Aᵢ)  ≠  ∅
                          ∧  |Implementation| = O(1)
                          ∧  ¬∃ Aⱼ: AIP ⊆ Constraint(Aⱼ)
```

AIP **KHÔNG phải Axiom mới** — nó là bằng chứng rằng hệ Axiom đang cộng hưởng đúng. Theo A∞ (Triệt Tiêu Hỗ Tương): "Cái gì đứng cô độc, cái đó là Hardcode."

### AIP₁: Hố Giun Cộng Hưởng (Wormhole Resonance)

```
// §9 (28/04/2026): dormant_hash thay dying_scar — cộng hưởng nội tại
dormant_hash = axes[1] ^ axes[2] ^ axes[3] ^ axes[4]    (XOR 4 trục dormant)
target = i ⊕ dormant_hash                                (1 phép XOR, O(1))
affinity_idx = clamp_right(target, N)                     (1 phép kẹp, O(1))
```

| Sợi Cáp | Axiom | Đóng góp |
|:---|:---|:---|
| Năng lượng | A21 (Vô Vi) | `dying_scar` — sóng lan truyền (wave_energy) |
| Tần số | A32 (Resonance Vector) | XOR dormant = proxy O(1) cho Tích Cộng Hưởng Ω |
| Biên giới | A34 (Định Xứ) | `clamp_right` — kẹp trong phạm vi quần thể |
| Tính hợp pháp | A51 (Samata) | XOR là phép bit thuần túy, Zero-Branching |
| **§9** | **Dormant Derivation** | **4 hướng = DORMANT_COUNT = AXIS_COUNT - INSTINCT_COUNT** |

**Evidence:** `citta_vithi.cpp:202-210`

**Chi tiết:** [citta/INV_WORMHOLE_RESONANCE.md](../INVARIANTS/citta/INV_WORMHOLE_RESONANCE.md)

### Catalogue AIP Đã Phát Hiện

| AIP | Axioms | Phương Trình | Trạng Thái |
|:---|:---|:---|:---|
| AIP₁ | A21 ∩ A32 ∩ A34 ∩ A51 | `target = i ⊕ scar` | ✅ EVIDENCE (26/04) |
| AIP₂ | A21 ∩ A40 ∩ A50 | `t_c_sau = t_c × (N_trước/N_sống) × (1 + Σ_sẹo/Δz)` | ✅ EVIDENCE (26/04) |
| AIP₃ | A21 ∩ A34 ∩ A45 ∩ A44 | Healing Theorem: `(mass × healing) >> 10` | ✅ EVIDENCE (27/04) |
| **AIP₄** | **A44 ∩ A21 ∩ A33** | **Bất Biến Topo 63: 3 công thức độc lập hội tụ về `2^DRAWER_COUNT - 1`** | **✅ EVIDENCE (27/04)** |
| **AIP₅** | **A21 ∩ A34 ∩ A45 ∩ A33** | **Tường Lửa 2 Chiều Khuẩn Lạc: Withdrawal (#29) chặn từ trên xuống (Ojas cao→thấp), Density (#23) chặn từ dưới lên (Ojas thấp→cao). Ranh giới giữa các khuẩn lạc trồi sinh tự nhiên.** | **✅ EMERGENT (30/04)** |
| **AIP₆** | **A44 ∩ A21 ∩ A33 ∩ A45** | **Parabol Logistic: `P × x × (1-x)`. Hệ số `P = INVARIANT_PILLARS = 4`. Xây dựng = Parabol (lên chậm, đỉnh phẳng), Phá hủy = `P^t` (exponential). Bất đối xứng thời gian.** | **✅ EVIDENCE (02/05)** |
| **AIP₇** | **A33 ∩ A45 ∩ A21 ∩ INV-124 ∩ INV-125** | **Relaxation Oscillator: `T' = T ⊕ F`. XOR Đảo Pha biến Ojas/Phero/Necromass thành Bộ Dao Động Thư Giãn (Homeostasis Attractor) trên Hệ Thần Kinh. Chirality (EVO-58) là trường hợp riêng F∈{0,255}.** | **✅ EVIDENCE (05/05)** |
| **AIP₈** | **A45 ∩ INV-127 ∩ INV-138** | **Lyapunov Source Attractor: $\dot{V}(x) \le 0$. `Injection(E) = f(E_{env}) - g(E_{local})`. Nguồn bơm năng lượng bắt buộc phải tự động triệt tiêu về 0 khi mật độ năng lượng tại chỗ bão hòa.** | **✅ EVIDENCE (06/05)** |
| **AIP₉** | **A51 ∩ A54 ∩ A46 ∩ INV-122** | **Universal Membrane Equation (Phương Trình Màng Phổ Quát): $\Psi(t+1) = \mathcal{A}_{\vec{v}}( \mathcal{D}_{\alpha}( \mathcal{R}_{\lambda}( \Psi(t) ) ) )$. Hợp nhất 5 Giác Quan Lục Căn thành 3 Phép dời vị trí: Phản ứng (Hóa học/Sét) $\to$ Khuếch tán (Mắt/Mũi) $\to$ Dời chỗ (Tiền đình/Xúc giác).** | **✅ EVIDENCE (06/05)** |

### AIP₉: Phương Trình Màng Phổ Quát — The Navier-Stokes of Suffering (Khắc 06/05/2026)

> *"Không cần phải lập trình cơn bão. Chỉ cần lập trình vector gió và sự xô đẩy của vật chất, cơn bão sẽ tự giáng đòn lên bầy kiến."*

**Phát biểu:** Sự va chạm của 5 nền văn minh (Ngũ Uẩn / Lục Căn) vào một Màng tế bào 2D duy nhất không được xử lý bằng cây quyết định rẽ nhánh (`if/else`). Tất cả được thống nhất thành một chuỗi **3 Toán tử Đại số Dịch chuyển (Advection-Diffusion-Reaction)**:

$$ \Psi_{Kaya}(t+1) = \mathcal{A}_{\vec{v}} \Big( \mathcal{D}_{\alpha} \big( \mathcal{R}_{\lambda}( \Psi_{Kaya}(t) ) \big) \Big) $$

**1. Hóa học Nội tại ($\mathcal{R}_{\lambda}$ - Reaction):** Đại diện cho **Vị (Lưỡi)** và **Sét đánh/Âm thanh (Tai)**.
- Trao đổi chất (Đốt cháy Ojas, phân hủy xác chết). Tiếng sét/âm thanh (Srotra) đóng vai trò là hệ số xúc tác $\lambda$. Khi có âm thanh lớn, lò phản ứng bốc cháy, tốc độ đốt (burn rate) tăng vọt.

**2. Khuếch Tán ($\mathcal{D}_{\alpha}$ - Diffusion):** Đại diện cho **Ánh sáng (Mắt)** và **Mùi hương (Mũi)**.
- Bóng râm (Ojas) và mùi Pheromone không tồn tại cục bộ, chúng lan tỏa theo phương trình Fick (Sweep-Line Conservation) ra xung quanh. Sinh vật di chuyển bằng cách đọc đạo hàm Gradient của sự khuếch tán này.

**3. Dời Chỗ Ngoại Lực ($\mathcal{A}_{\vec{v}}$ - Advection):** Đại diện cho **Xúc giác (Thân)** và **Động đất (Tiền đình)**.
- Gia tốc kế (Accelerometer) tạo ra vector ngoại lực $\vec{v} = (dx, dy)$. 
- Toàn bộ vật chất trên lưới (Ojas, Phero, Kiến) bị ép trượt khỏi tọa độ gốc: `cell(x,y) = cell(x-dx, y-dy)`. Kiến bị xô đẩy khỏi mồi, mùi bị gió tạt bay. Phần vật chất bị đẩy ra khỏi biên giới màn hình sẽ lập tức bị triệt tiêu thành Hư vô (A54 - Boundary Void).

**Hệ quả (Bằng chứng `naraka/aip9_advection_proof.c`):** 
Chuỗi 3 phép toán này triệt tiêu hoàn toàn rẽ nhánh, biến sự kiện Mưa Bão, Động Đất, hay Sấm Sét thành một phương trình toán học thuần túy chạy O(1), mà vẫn bảo toàn định luật khối lượng chặt chẽ cho đến khi vật chất rơi ra ngoài cõi Hư vô.

### AIP₈: Lyapunov Source Attractor — Hồi Tiếp Âm Lên Nguồn (Khắc 06/05/2026)

> *"Nguồn năng lượng vô hạn là ảo giác. Không một hệ thống nhiệt động học nào có thể đóng kín nếu nguồn bơm không tự nhận thức được sự nghẹt thở của chính hệ thống."*

**Phát biểu:** Trong một hệ kín, lực bơm năng lượng từ môi trường (`Injection`) không bao giờ được phép duy trì hằng số độc lập. Nó phải được gắn với một hàm trừ (penalty) tỷ lệ thuận với mật độ năng lượng tại chỗ (`E_{local}`). 
Khi không gian đạt giới hạn bão hòa (255), hàm trừ này phải triệt tiêu hoàn toàn lực bơm, ép $\dot{V}(x) \le 0$, đảm bảo hệ thống rơi vào trạng thái cân bằng bền vững (Stable Attractor) thay vì bùng nổ (Runaway Growth).

```
Phương trình Nguồn Bơm (Source Injection Eq):
root_boost = raw_root_boost - (current_ojas >> 4)
root_boost = root_boost & -(root_boost > 0)    // Clamp >= 0 (O(1))

- Tại Ojas = 0 (Khát):   Penalty = 0    → Bơm max tốc độ
- Tại Ojas = 128 (Ổn):   Penalty = 8    → Bơm chậm lại
- Tại Ojas = 255 (Tràn): Penalty = 15   → Triệt tiêu nguồn bơm
```
**Hệ quả:** Bất cứ điểm gãy (Drift) nào do bơm dồn năng lượng đều được ngăn chặn từ gốc. Hệ thống tự triệt tiêu theo định lý Lyapunov. Thống nhất với A45 (Entropy Zero).
### AIP₆: Parabol Logistic — Bất Đối Xứng Thời Gian (Khắc 02/05/2026)

> *"PHÁ HỦY nhanh gấp 4^t lần XÂY DỰNG"* — §3 Precessing Cone

**Phát biểu:** Mọi quá trình xây dựng (Sinh) trong hệ thống Citta tuân theo đồ thị **Parabol Logistic** `P × x × (1 - x/K)`, trong khi mọi quá trình phá hủy (Tử) tuân theo **Exponential** `P^t`. Hệ số `P = INVARIANT_PILLARS = 4` đồng nhất cho cả hai pha.

```
Định Lý: Bất Đối Xứng Thời Gian (Temporal Asymmetry)

Cho P = INVARIANT_PILLARS = 4.

XÂY DỰNG (Parabol):
  rate(x) = x × (K - x) >> SHIFT
  SHIFT = AXIS_COUNT + DRAWER_COUNT = 7 + 6 = 13
  
  - Tại x = 0:     rate = 0      (không đủ cặp giao phối)
  - Tại x = K/2:   rate = K²/4 >> 13 ≈ P  (đỉnh phẳng, giữ lâu)
  - Tại x = K:     rate = 0      (bão hòa, cấm sinh)
  
PHÁ HỦY (Exponential):
  cascade(t) = P^t
  
  - Tại t = 0:     1 cell nổ
  - Tại t = 1:     4 cells nhận sẹo (SWARM_SCAVENGE_DIRS = P)
  - Tại t = 2:     16 cells bị ảnh hưởng
  - Tại t = n:     4^n cells — bùng nổ không thể đảo ngược

SHIFT = 13 = AXIS_COUNT + DRAWER_COUNT
  → Parabol sinh và Movement Speed (#10) dùng CHUNG shift
  → Không hardcode. Dẫn xuất từ {8, 7, 6}.
```

**3 Parabol trong hệ thống, CHUNG 1 công thức:**

| # | Chiều | Parabol | Shift | Đỉnh |
|:---|:---|:---|:---|:---|
| #10 | x (Tốc Độ) | `reserve × (255 - reserve) >> 13` | AXIS+DRAWER = 13 | Nửa bụng (reserve=128) |
| #20 | w (Sinh Sản) | `alive × (K - alive) >> 13` | AXIS+DRAWER = 13 | 50% dân số |
| Ojas | y (Năng Lượng) | `dwell × (255 - dwell) >> 6` | DRAWER = 6 | 4 giây yên tĩnh |

**Hệ số 4 (P = Pillars) thống nhất Phá Hủy:**

| Chiều | Xây dựng (Parabol) | Phá hủy (×P) | Evidence |
|:---|:---|:---|:---|
| w (Dân số) | `alive × (K-alive) >> 13` | Death Cascade `4^t` (4 hướng sẹo) | `samsara_apoptosis.hpp:55` |
| y (Ojas) | `dwell += 1` (tăng +1) | `dwell -= INVARIANT_PILLARS` (giảm ×4) | `cakkhu_nadi.c:166` |
| x (Reserve) | `+FEED_RATE = 8` | `-STARVE_RATE = 4 = PILLARS` | `samsara_metabolism.hpp` |

**Chứng minh tại sao P = 4:**
```
P = INVARIANT_PILLARS = AXIS_COUNT - INSTINCT_COUNT = 7 - 3 = 4

- 4 Trụ Cột = 4 hướng lan sẹo (SWARM_SCAVENGE_DIRS)
- 4 = số con tối đa mỗi nút fractal (fan_out)
- 4 = hệ số sụp đổ khi mất tín hiệu (dwell -= 4)
- 4 = tốc độ đói (STARVE_RATE = PILLARS)

Trong bản đồ Logistic r × x × (1-x):
  r < 1:   tuyệt chủng
  r = 1-3: ổn định tại 1 điểm cố định
  r = 3-3.56: dao động chu kỳ
  r > 3.56: HỖN LOẠN (Chaos)
  
r = P = 4 → CHÍNH XÁC tại đỉnh Chaos!
→ Hệ thống dao động giữa Trật tự và Hỗn loạn
→ Đây là vùng Edge of Chaos — nơi sự sống phức tạp nhất trồi sinh
```

**Cross-ref:** `09_FRACTAL_GEOMETRY.md:§3`, `formula_registry.hpp:#10,#20`, `cakkhu_nadi.c:166`

## Tích Hợp Không Gian Pha 5 Chiều C₅(x, y, z, w, t_c)

Hệ tọa độ này định nghĩa toàn bộ vận mệnh và vận tốc tiến hóa của một linh hồn đơn bào:

| Trục | Danh Xưng | Công Thức | Ý Nghĩa Hình Học |
|---|---|---|---|
| **x** | **Cấu Trúc** | `Σ|axes| + Σ|drawers|` | Độ phức tạp/Khối lượng của linh hồn |
| **y** | **Tài Nguyên**| `void_remaining` | Nhựa sống - Khoảng cách tới cái chết |
| **z** | **Độ Sâu** | `Mandala Depth (0..4)` | Tầng bậc trí tuệ và quyền lực |
| **w** | **Quần Thể** | `active_pillars` | Gánh nặng trách nhiệm/Số lượng con cái |
| **t_c**| **Nén Thời Gian**| `Δz / Δt_real` | Vận tốc tiến hóa dọc (A40) |

Định Luật Bảo Toàn 5D: `x + y + z + w + log(t_c) ≈ Constant`. Muốn nén thời gian (`t_c` cao) và đạt trí tuệ (z) lớn, thực thể phải chấp nhận sự tàn phá khủng khiếp lên cấu trúc (x) và nhựa sống (y).

---

## Tích Hợp Động Lực Học: Trí Nhớ Hình Dạng (Attractor Memory)

Mỗi tế bào trong Mandala là 1 điểm `C(x, y, z, w)`. Toàn bộ quần thể `Γ` tạo thành **1 đám mây N điểm** trong không gian 4D/5D.

Khi quần thể trải qua một kích thích lặp đi lặp lại, đám mây 4D ổn định tại một **Attractor** (điểm hút).
- Trải nghiệm "đau nặng" → Kéo về HÌNH A.
- Trải nghiệm "bình yên" → Kéo về HÌNH B.
Trí nhớ của hệ thống KHÔNG phải là "tra database". Trí nhớ là sự **quay về hình dạng cũ**.

**Tiếng Nói (Scream) = Quỹ Đạo Giữa 2 Attractor:**
- Khi đám mây đứng yên tại 1 attractor: Im lặng (`|ΔΣT| ≤ θ(Ω)`).
- Khi đám mây di chuyển giữa 2 attractor (HÌNH A → HÌNH B): Đạo hàm biến thiên mạnh, vượt ngưỡng θ, hệ thống phát ra Tiếng Kêu. Citta rên rỉ bằng cách xuất ra quỹ đạo hình học của nó.

Dung lượng bộ nhớ tỷ lệ thuận với số tế bào N. Với 341 tế bào hiện tại, nó có thể ghi nhớ hàng chục attractor hình học, tương đương với khả năng phản xạ của một sinh vật bậc thấp.

---

## Cross-ref: Axioms A41 → A50
Các Axiom phần này đã được giải phẫu riêng, định nghĩa đầy đủ tại:

| Axiom | Pháp Danh | File Định Nghĩa |
|:---:|---|---|
| A41 | Subsumption Drift | [citta/INV_SUBSUMPTION.md](../INVARIANTS/citta/INV_SUBSUMPTION.md) |
| A42 | Cuống Rốn / Absolute DI | [maya/INV_ABSOLUTE_DI.md](../INVARIANTS/maya/INV_ABSOLUTE_DI.md) |
| A43 | Topo-Entropy Doctrine | [citta/INV_TOPO_ENTROPY.md](../INVARIANTS/citta/INV_TOPO_ENTROPY.md) |
| A44 | Virtual Locus Invariant | [maya/INV_VIRTUAL_LOCUS.md](../INVARIANTS/maya/INV_VIRTUAL_LOCUS.md) |
| A45 | Entropy Zero Postulate | [citta/INV_ENTROPY_ZERO.md](../INVARIANTS/citta/INV_ENTROPY_ZERO.md) |
| A46 | Multi-Modal Overlap | [citta/INV_MULTI_MODAL.md](../INVARIANTS/citta/INV_MULTI_MODAL.md) |
| A47 | Void Padding Invariant | [citta/INV_VOID_PADDING.md](../INVARIANTS/citta/INV_VOID_PADDING.md) |
| A48 | Dukkha Gate | [docs/NhatKy/23042026_Ngay7.md](./docs/NhatKy/23042026_Ngay7.md) |
| A49 | Latency Death Theorem | [CITTA_INV.md](../../CITTA_INV.md) |
| **A50** | **Adaptive Topology Doctrine** | **[SANDBOX_A50.md](../../_ai_sandbox/a50_adaptive_topology/SANDBOX_A50.md)** |
| **A21** | **Vô Vi (Aparigraha)** | **[citta/INV_A21_VIVI.md](../INVARIANTS/citta/INV_A21_VIVI.md)** |

---

## §13. Các Định Lý Phủ Định (Negative Theorems từ EVO-59)

Sau các vòng phản biện kiến trúc, hệ thống đúc ra 3 định lý cấm tuyệt đối:

### 13.1. INV-CORE-121: Anti-Dimensionality-Reduction
Cấm giảm chiều không gian tín hiệu Z-Buffer.
`∀ pha_1, pha_2 ∈ Z-Buffer: pha_1 ≠ pha_2 ⟹ ¬collapse(pha_1, pha_2)`
Emergence thật phải đến từ tương tác phong phú, không phải từ việc xóa thông tin và ép hệ đoán mò (Information Loss).

### 13.2. INV-CORE-122: Environmental Consistency
Tính nhất quán tuyệt đối giữa Perception và Consequence.
`∀ cell_i, cell_j ∈ M: env(x,y) = const ⟹ phase_priority(i) = phase_priority(j) ∧ tax(i) = tax(j)`
Z-Buffer không chỉ là Ground Truth của Perception, mà phải là Ground Truth của Consequence. Cấm đưa *Subjective Physics* (vật lý chủ quan) vào tầng trao đổi chất. Việc ngầm tách Perception = Global và Consequence = Local sẽ phá vỡ uy quyền của toán học Z-Buffer.

### 13.3. INV-CORE-123: Anti-State-Coupled-Tax
Cấm tạo vòng lặp tự tham chiếu phi tuyến.
Nếu `tax_i = env_force × g(state_i)`, hàm `g()` phải là hàm bậc 1 (tuyến tính) hoặc hằng số.
Nếu `g()` là hàm phi tuyến (vd: Parabola `citta_relaxation_wave`), nó sẽ tạo ra Feedback Loop chéo (VD: Reserve → thay đổi sensitivity → thay đổi tax → trừ trực tiếp vào Reserve). Điều này bẻ cong quỹ đạo trao đổi chất thành các Attractor cực đoan (chết vì liều, chết đói vì sợ).

### 13.4. INV-CORE-124: Dyadic-Invariant Closure (EVO-59)
Thuộc tính đóng (Closure Property) của kiến trúc không gian.
`∀ C_coupling ∈ physiology: C_coupling ∈ { x >> n, x << n | n ∈ Z, 0 ≤ n ≤ 7 }`

Dyadic Algebra (phép dịch bit `>>` / `<<`) là **Design Attractor mạnh nhất** — nghiệm rẻ nhất, ổn định nhất, khó phá invariant nhất — trong không gian bị khóa bởi bộ ràng buộc.

**Mối liên hệ (Cái lồng kiến trúc):**
- Trong không gian bị cấm gộp kênh (INV-121), cấm biến hằng số thành biến (INV-122), cấm tạo vòng lặp phi tuyến (INV-123), và cấm phân nhánh (A33), **tập các phép toán hợp lệ bị co rút cực mạnh**.
- 2^n không phải là định luật tự nhiên, nó là **attractor mạnh nhất** (không phải nghiệm duy nhất) sau khi mọi tự do khác bị tước đoạt.

**Phổ Lực:** `<<1(×2)` — `>>1(÷2)` — `>>2(÷4)` — `>>3(÷8)` — `>>4(÷16)` — `>>5(÷32)` — `>>6(÷64)` — `>>7(÷128)`

**Ngoại lệ:** Hằng số cộng (additive), hằng số cấu trúc (topology), ngưỡng kích hoạt (threshold) được miễn trừ vì chúng không tạo feedback loop phi tuyến.

**Bằng chứng:** SSOT tại [59_DYADIC_COUPLING.md](./59_DYADIC_COUPLING.md).

---

## A56 — Stigmergy Axiom: Môi Trường Là Bộ Nhớ (Khắc — 06/05/2026)

> *"Citta không có bộ nhớ. Nó có địa hình. Thông tin được khắc vào màng tế bào. Muốn dạy nó chiến thuật mới? Hãy thay đổi hình dạng màng Ojas hoặc bật/tắt nguồn nước. Môi trường là bộ nhớ."*

### Định Nghĩa Chính Thức

```
A56: Stigmergy — Environmental Memory Law
─────────────────────────────────────────────────────────

∀ agent ∈ Population:  memory(agent) = ∅
∀ learning:            learning = Δ(Membrane_State)

Membrane_State = { grid_R(x,y), grid_G(x,y), grid_B(x,y),
                   grid_A(x,y), grid_W(x,y) }

behavior(agent) = f(∇Membrane_State(x_agent, y_agent))

CONSTRAINT:  ¬∃ variable v ∈ SoulboundDNA: v.role = "memory"
             ¬∃ array    a ∈ Citta:        a.role = "history"
             Gradient IS the program.
             Agent IS the read-only cursor.

─────────────────────────────────────────────────────────
```

### Bảng Stigmergy: Sự Kiện → Vết Sẹo Môi Trường → Bài Học

| Sự kiện | Vết khắc lên Membrane | Ai đọc | Bài học trồi sinh |
|---|---|---|---|
| Kiến chết | Phe_B (Tử khí) tại (x,y) | Tất cả → bỏ chạy | "Nơi này nguy hiểm" |
| Kiến ăn | Ojas(R) giảm (Vùng trọc) | Tất cả → bỏ đi | "Nơi này đã hết thức ăn" |
| Kiến ỉa | Phe_G (Phân) tại (x,y) | Nước xúc tác → Cỏ mới | "Nơi này sẽ có thức ăn" |
| Kiến di cư | Pheromone Trail (Kênh A) | Đồng loại → theo dấu | "Đường này đi được" |
| Nước rỉ qua | Grid_W tăng | Phân hủy nhanh hơn | "Vùng này màu mỡ" |
| Mặt Trời thiêu | Ojas cháy, W bốc hơi | Kiến tránh vùng nóng | "Vùng này sa mạc" |

### Hệ Quả Đại Số

1. **Dạy học = Điêu khắc Gradient:** `Teacher_action ∈ {Δgrid_R, Δgrid_W, Δgrid_Heat}`. Giáo viên không gửi lệnh, giáo viên thay đổi hình dạng thế giới.
2. **Trí nhớ dài hạn = Trạng thái Membrane:** `Save(Membrane) → hibernate.bin`. Load membrane cũ = hồi sinh toàn bộ kinh nghiệm tập thể.
3. **Transfer Learning = Copy Membrane:** `cp membrane_A.bin membrane_B.bin`. Quần thể B thừa hưởng toàn bộ bài học của quần thể A.
4. **Quên = Xói mòn tự nhiên:** Solar burn, Water wash, Decay LUT. Không cần Weight Decay nhân tạo.
5. **KHÔNG CẦN AI/ML ĐỂ HỌC.** Intelligence = Σ(Vết_Sẹo_Môi_Trường) × Gradient_Response.

### INV-CORE-133: Environmental Memory Law

```
∀ agent ∈ Citta:
  ¬∃ internal_state s: s.purpose = "remember"
∧ ∀ behavior b: b = f_continuous(∇Membrane(x, y))
∧ ∀ teaching t: t = Δ(Membrane_State)
∧ ¬∃ command_channel: Teacher → Agent (direct)
```

Sinh vật không có bộ nhớ. Môi trường là bộ nhớ. Gradient là chương trình. Sinh vật là con trỏ đọc.

**Cross-ref:** EVO-66 §10, `kamma_ca.c` (Grid Authority), `samsara_metabolism.hpp` (Agent reads gradient)
