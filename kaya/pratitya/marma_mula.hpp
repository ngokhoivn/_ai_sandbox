// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
#pragma once

#include "raksha_dharma.h"
// BARD FIRE: alloc.h b00fcrned

#define KARMA_BACKEND_API extern

#ifdef  __cplusplus
extern "C" {
#endif

    typedef struct karma_backend_buffer_type * karma_backend_buffer_type_t;
    typedef struct karma_backend_buffer * karma_backend_buffer_t;
    typedef struct karma_backend * karma_backend_t;
    typedef void * karma_backend_graph_plan_t;
    typedef struct karma_backend_device * karma_backend_dev_t;

    // Thiết chế Bardo chỉ thừa nhận 1 Luồng CPU cốt tủy
    enum karma_backend_dev_type {
        KARMA_BACKEND_DEVICE_TYPE_CPU,
        // ĐÃ LÓC THỊT: GPU, IGPU, META
    };

    void                           karma_backend_buffer_free          (karma_backend_buffer_t buffer);
    void *                         karma_backend_buffer_get_base      (karma_backend_buffer_t buffer);
    size_t                         karma_backend_buffer_get_size      (karma_backend_buffer_t buffer);
    enum karma_status               karma_backend_buffer_init_tensor   (karma_backend_buffer_t buffer, struct karma_tensor * tensor);
    void                           karma_backend_buffer_clear         (karma_backend_buffer_t buffer, uint8_t value);
    void                           karma_backend_buffer_reset         (karma_backend_buffer_t buffer);

    void karma_backend_tensor_set   (      struct karma_tensor * tensor, const void * data, size_t offset, size_t size);
    void karma_backend_tensor_get   (const struct karma_tensor * tensor,       void * data, size_t offset, size_t size);
    void karma_backend_tensor_memset(      struct karma_tensor * tensor,     uint8_t value, size_t offset, size_t size);

    enum karma_status karma_backend_graph_compute      (karma_backend_t backend, struct karma_cgraph * cgraph);

    // CPU buffer types are always available
    karma_backend_buffer_t      karma_backend_cpu_buffer_from_ptr(void * ptr, size_t size);
    karma_backend_buffer_type_t karma_backend_cpu_buffer_type(void);

    // ĐÃ LÓC THỊT: Scheduler (karma_backend_sched_*)
    // ĐÃ LÓC THỊT: Meta Device & Tensor Parallelism
    // ĐÃ LÓC THỊT: Async & Event Stream
    // ĐÃ LÓC THỊT: Dynamic Library Loader (Plugin)

#ifdef  __cplusplus
}
#endif
