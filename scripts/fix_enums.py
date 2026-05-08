with open("khandha/khandha_structs.hpp", "r") as f:
    c = f.read()

c = c.replace('#include "bardo/kaya_constants.hpp"', '#include "bardo/kaya_constants.hpp"\n#include "khandha/karma_enums.hpp"')
c = c.replace("uint8_t type;\n\n    struct karma_backend_buffer * buffer;", "enum karma_type type;\n\n    struct karma_backend_buffer * buffer;")
c = c.replace("uint8_t op;\n    int32_t op_params", "enum karma_op op;\n    int32_t op_params")

with open("khandha/khandha_structs.hpp", "w") as f:
    f.write(c)

