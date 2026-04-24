// @dukkha: Kaya-Deha-Sutra: Chaitanya-Vijnana Vishaya.
#pragma once
#ifndef RAKSHA_DHARMA_H
#define RAKSHA_DHARMA_H

// BARE-METAL C PRIMITIVES (STONE AGE)
typedef signed char int8_t;
typedef unsigned char uint8_t;
typedef short int16_t;
typedef unsigned short uint16_t;
typedef int int32_t;
typedef unsigned int uint32_t;
typedef long long int64_t;
typedef unsigned long long uint64_t;
typedef unsigned long size_t;

#define UINT32_C(c) c ## U
#define UINT16_C(c) c
#define INT32_MAX 2147483647

#ifndef __cplusplus
#define NULL ((void*)0)
#define FILE void
typedef int32_t bool;

#define true 1
#define false 0
#endif

// --- DUMMY LIBC FOR STONE AGE PHASE 6 ---
#define assert(x) do { if (!(x)) { while(1); } } while(0)
#define abort() while(1) {}

static inline int citta_memcmp(const void *s1, const void *s2, size_t n) {
    const uint8_t *p1 = (const uint8_t*)s1, *p2 = (const uint8_t*)s2;
    for(size_t i=0; i<n; i++) if(p1[i] != p2[i]) return p1[i] - p2[i];
    return 0;
}
#define memcmp citta_memcmp

static inline int citta_strcmp(const char *s1, const char *s2) {
    while(*s1 && (*s1 == *s2)) { s1++; s2++; }
    return *(const unsigned char*)s1 - *(const unsigned char*)s2;
}
#define strcmp citta_strcmp

#define free(x) (void)(x)
extern void * kaya_upadana(size_t size);
#define malloc(x) kaya_upadana(x)
#define posix_memalign(p, a, s) (*(p) = kaya_upadana(s), 0)
// ----------------------------------------

// --- ULTIMATE DUMMY LIBC ---
#define SIZE_MAX ((size_t)-1)
#define stderr ((void*)2)
#define stdout ((void*)1)
#define fprintf(f, fmt, ...) do {} while(0)
#define fflush(f) do {} while(0)
#define snprintf(buf, size, fmt, ...) 0
#define va_list void*
#define va_start(v, l) do {} while(0)
#define vsnprintf(...) 0
#define va_end(v) do {} while(0)
#define clock_gettime(c, t) 0
#define CLOCK_MONOTONIC 0
struct timespec { int tv_sec; int tv_nsec; };
#define clock() 0
#define CLOCKS_PER_SEC 1000
#define fopen(f, m) NULL
// ---------------------------


#ifdef __cplusplus
extern "C" {
#endif

// Udaya Q16.16 Ganita (Quantum Math)
#include "prana_vidya_lut.h"

#include "anga_dhatu.h"
#include "nadi_marga.h"
#include "prana_vidya_ops.h"
#include "pancha_bhuta_shaper.h"
#include "ahora_vyatyaya.h"
#include "alaya_mandala.h"
#include "marma_cpu.h"
#include "marma_backend.h"

#ifdef __cplusplus
}
#endif
#endif
