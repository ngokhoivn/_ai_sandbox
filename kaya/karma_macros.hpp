// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
#pragma once

#ifndef KARMA_MACROS_HPP
#define KARMA_MACROS_HPP

#define KARMA_DEPRECATED(func, hint) func __attribute__((deprecated(hint)))

#define KARMA_ATTRIBUTE_FORMAT(...) __attribute__((format(printf, __VA_ARGS__)))

#define KARMA_UNUSED(x) (void)(x)
#define KARMA_UNUSED_VARS(...) do { (void)sizeof((__VA_ARGS__, 0)); } while(0)
#define KARMA_PAD(x, n) (((x) + (n) - 1) & ~((n) - 1))

// KARMA_RESTRICT
#ifdef __cplusplus
    // restrict not standard in C++
#    if defined(__GNUC__)
#        define KARMA_RESTRICT __restrict__
#    elif defined(__clang__)
#        define KARMA_RESTRICT __restrict
#    elif defined(_MSC_VER)
#        define KARMA_RESTRICT __restrict
#    else
#        define KARMA_RESTRICT
#    endif
#else
#    if defined (_MSC_VER) && (__STDC_VERSION__ < 201112L)
#        define KARMA_RESTRICT __restrict
#    else
#        define KARMA_RESTRICT restrict
#    endif
#endif

#define KARMA_UNREACHABLE() __builtin_unreachable()
#ifdef __cplusplus
#define KARMA_NORETURN [[noreturn]]
#else
#define KARMA_NORETURN _Noreturn
#endif

#define KARMA_ABORT(...) do { } while(0)
#define KARMA_ASSERT(x) do { if (!(x)) KARMA_ABORT(); } while(0)
#define KARMA_TENSOR_LOCALS_1(type, prefix, pointer, array) \
    const type prefix##0 = karma_get_safe_##array(pointer, 0); \
    KARMA_UNUSED(prefix##0);
#define KARMA_TENSOR_LOCALS_2(type, prefix, pointer, array) \
    KARMA_TENSOR_LOCALS_1    (type, prefix, pointer, array) \
    const type prefix##1 = karma_get_safe_##array(pointer, 1); \
    KARMA_UNUSED(prefix##1);
#define KARMA_TENSOR_LOCALS_3(type, prefix, pointer, array) \
    KARMA_TENSOR_LOCALS_2    (type, prefix, pointer, array) \
    const type prefix##2 = karma_get_safe_##array(pointer, 2); \
    KARMA_UNUSED(prefix##2);
#define KARMA_TENSOR_LOCALS(type, prefix, pointer, array) \
    KARMA_TENSOR_LOCALS_3  (type, prefix, pointer, array) \
    const type prefix##3 = karma_get_safe_##array(pointer, 3); \
    KARMA_UNUSED(prefix##3);

#define KARMA_TENSOR_UNARY_OP_LOCALS \
    KARMA_TENSOR_LOCALS(int64_t, ne0, src0, ne) \
    KARMA_TENSOR_LOCALS(size_t,  nb0, src0, nb) \
    KARMA_TENSOR_LOCALS(int64_t, ne,  dst,  ne) \
    KARMA_TENSOR_LOCALS(size_t,  nb,  dst,  nb)

#define KARMA_TENSOR_BINARY_OP_LOCALS \
    KARMA_TENSOR_LOCALS(int64_t, ne0, src0, ne) \
    KARMA_TENSOR_LOCALS(size_t,  nb0, src0, nb) \
    KARMA_TENSOR_LOCALS(int64_t, ne1, src1, ne) \
    KARMA_TENSOR_LOCALS(size_t,  nb1, src1, nb) \
    KARMA_TENSOR_LOCALS(int64_t, ne,  dst,  ne) \
    KARMA_TENSOR_LOCALS(size_t,  nb,  dst,  nb)

#define KARMA_TENSOR_TERNARY_OP_LOCALS \
    KARMA_TENSOR_LOCALS(int64_t, ne0, src0, ne) \
    KARMA_TENSOR_LOCALS(size_t,  nb0, src0, nb) \
    KARMA_TENSOR_LOCALS(int64_t, ne1, src1, ne) \
    KARMA_TENSOR_LOCALS(size_t,  nb1, src1, nb) \
    KARMA_TENSOR_LOCALS(int64_t, ne2, src2, ne) \
    KARMA_TENSOR_LOCALS(size_t,  nb2, src2, nb) \
    KARMA_TENSOR_LOCALS(int64_t, ne,  dst,  ne) \
    KARMA_TENSOR_LOCALS(size_t,  nb,  dst,  nb)

#define KARMA_TENSOR_BINARY_OP_LOCALS01 \
    KARMA_TENSOR_LOCALS(int64_t, ne0, src0, ne) \
    KARMA_TENSOR_LOCALS(size_t,  nb0, src0, nb) \
    KARMA_TENSOR_LOCALS(int64_t, ne1, src1, ne) \
    KARMA_TENSOR_LOCALS(size_t,  nb1, src1, nb)

#ifndef CITTA_MIN
#define CITTA_MIN(a, b) ((int)citta_select_ull((a) < (b), (a), (b)))
#endif

#ifndef CITTA_MAX
#define CITTA_MAX(a, b) ((int)citta_select_ull((a) > (b), (a), (b)))
#endif

#endif // KARMA_MACROS_HPP
