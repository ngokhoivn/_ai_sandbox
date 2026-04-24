# L1 — Algebra Invariants (never change, violation = system broken)

| ID | Name | Definition | Enforcement |
|---|---|---|---|
| L1-001 | Determinism | Implements **A1**: `f(Σ) → A` là hàm thuần, cùng input → cùng output | TypeScript strict |
| L1-002 | Reducer Exclusivity | Chỉ reducer được phép mutate state | `audit:core` |
| L1-003 | Intent Boundary | Components chỉ dispatch intent, không touch state trực tiếp | `audit:intent:callsites` |
| L1-004 | Dual-Path Convergence | eval() path ≡ IR path cho cùng block | `audit:invariants:sprint4` |
| **ECB-001** | **Execution Commit Barrier** | **Engine execution MUST be triggered ONLY after state commit, from a single barrier point. `f_exec` MUST follow `f₃` commit.** | **A14 (Behavior Algebra Part III)** |
| **L1-005** | **Discrete State Stability** | **During one execution cycle, state S MUST be stable. No partial/intermediate state observable by engine.** | **Theorem 4 (Behavior Algebra Part III)** | **Enforced by ECB-001** |
| **L1-007** | **Execution Purity** | **Engine execution (`f_exec`) MUST depend ONLY on committed state S, not on intermediate signals, queues, or external inputs.** | **A14 + code review** |
| **L1-008** | **Browser Supremacy (Trình Duyệt là Não, Hub là Cơ)** | **Toàn bộ trí tuệ (AST, Reducer, State, Pipeline) nằm trong trình duyệt/app. Hub là cục sắt câm — chỉ nhận lệnh motor qua BLE. ZERO compilation, ZERO firmware upload, ZERO logic trên hub. Từ lúc đứa trẻ thả block đến lúc motor quay ≤ 1 tick JS (~0.1s). Vi phạm (push logic xuống hub) = phá huỷ toàn bộ Conveyor Belt + giết iteration speed của đứa trẻ.** | **Architecture review** |

---
