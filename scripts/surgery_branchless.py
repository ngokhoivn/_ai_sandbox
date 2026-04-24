import os
import re
import glob

# Triết lý: Diệt Ternary (?:) bằng Array Indexing O(1)
# inplace ? view() : dup() => fns[inplace]()

branchless_alloc = """
// [VACA_INVARIANT] Branchless Allocator O(1) via Function Pointers
static inline struct karma_tensor* karma_alloc_branchless(struct karma_context* ctx, struct karma_tensor* a, bool inplace) {
    typedef struct karma_tensor* (*alloc_fn_t)(struct karma_context*, const struct karma_tensor*);
    alloc_fn_t fns[2] = { (alloc_fn_t)karma_dup_tensor, (alloc_fn_t)karma_view_tensor };
    return fns[inplace](ctx, a);
}
"""

def process_file(filepath):
    with open(filepath, 'r') as f:
        content = f.read()

    original = content

    # 1. Inject branchless allocator if file uses the ternary
    ternary_target = "inplace ? karma_view_tensor(ctx, a) : karma_dup_tensor(ctx, a)"
    if ternary_target in content:
        content = content.replace(ternary_target, "karma_alloc_branchless(ctx, a, inplace)")
        
        # Insert allocator after includes
        if "karma_alloc_branchless" not in original: # Wait, original won't have it unless already there
            includes_end = content.rfind('#include')
            if includes_end != -1:
                next_newline = content.find('\n', includes_end)
                content = content[:next_newline+1] + branchless_alloc + content[next_newline+1:]

    # 2. Fix other ternaries
    # "inplace ? 1 : 0" -> "inplace"
    content = content.replace("inplace ? 1 : 0", "inplace")
    content = content.replace("inplace ? true : false", "inplace")

    # `a_zero = karma_scale(ctx, src, 0.0f)` has no ternary but `karma_is_empty(t0) ? karma_is_empty(t1) : ...`
    # Replace simple boolean ternaries
    # return karma_is_empty(t0) ? karma_is_empty(t1) : (cond1 && cond2)
    # => return (!karma_is_empty(t0) * (cond1 && cond2)) + (karma_is_empty(t0) * karma_is_empty(t1))
    
    if content != original:
        with open(filepath, 'w') as f:
            f.write(content)
        print(f"Purified: {filepath}")

for root, _, files in os.walk("kaya/vaca"):
    for file in files:
        if file.endswith(".c") or file.endswith(".h") or file.endswith(".cpp"):
            process_file(os.path.join(root, file))
