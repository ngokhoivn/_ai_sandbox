# INV_ABSOLUTE_DI — Đạo Luật Cuống Rốn (Absolute Dependency Injection, A42)

> *Đứa trẻ không tự bới rác đĩa cứng để tìm bầu vú. Nó nằm im và chờ Cổng Môn (Ayatana) bơm dòng sữa (Dữ liệu).*

Để đạt được Pure Function cực đoan tại Lớp Màng (Maya), **Axiom 42** định nghĩa Cấu trúc Topology Không gian của Hệ thống hoàn toàn Vô Hướng (Zero-Relative Topology).

### Ba Hệ Thức Toán Học Của Mạch Cuống Rốn

Cho tập hợp $N$ là toàn bộ các Tế Bào Màng (Veil Nodes). Với mọi tế bào con $f \in N$:

**1. Vi phân Không gian Triệt tiêu (Spatial Blindness):**
$$ \frac{\partial f}{\partial Space} = 0 $$
> Đạo hàm của một Node theo Không Gian luôn bằng 0. Mọi thao tác dời đổi thư mục Không gian xung quanh (đổi vị trí vật lý ổ cứng, bẻ đường dẫn `../`, `./`) hoàn toàn không làm suy suyển chức năng của Module $f$. Nó mù hoàn toàn về Tọa độ vì bên trong nó tuyệt đối không chứa toán tử Lấy Không Gian (`require`, `import`, `#include` vòng vèo).

**2. Hệ thức Khởi sinh Vô Vi (The Factory Law):**
$$ f \equiv \mathcal{K}(D_f) $$
> Tế bào $f$ tự thân không tồn tại ngay lập tức. Tính tồn tại vật lý tự trị của nó bị tước đoạt. Nó bắt buộc phải sinh ra từ một **Khuôn đúc Khởi Sinh** $\mathcal{K}$ (Factory Function). Khuôn $\mathcal{K}$ này nhận năng lượng/Dependencies $D_f$ từ bên ngoài đút vào. 

**3. Tính Độc Hành của Điểm Nút Kỳ Dị (The Gateway Singularity):**
$$ \exists! G \text{ (Gateway)} \implies G = \sum_{f \in N} \mathcal{K}_f(D_f) $$
> Trên toàn cõi Màng Nhận Thức, chỉ cho phép tồn tại Dành Riêng **1 Điểm Nút Singular** ($G$). $G$ là nơi duy nhất đắc quyền thâu tóm mọi vật chất $D_f$ để gọi khởi sinh tất cả các $f$ bên trong. Tức là, không module Cốt lõi nào được phép gọi `require()` ngoại trừ Gateway. Mọi sự sống bắt nguồn và được nối mạch (Wire) từ Cuống Rốn Gateway này. Máy chém `strike_maya.py` làm nhiệm vụ diệt trừ tất cả các module dám chối bỏ $G$ để tự đi tìm $D_f$.
