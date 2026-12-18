#ifndef QBN_UTILS
#define QBN_UTILS
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <stdarg.h>

#ifdef __STDC_VERSION__
#   define STD_C23 202311L
#   define STD_C17 201711L
#   define STD_C11 201111L
#   define STD_C99 199901L
#endif

#if defined(__GNUC__) || defined(__clang__)
//   https://gcc.gnu.org/onlinedocs/gcc-4.7.2/gcc/Function-Attributes.html
#    ifdef __MINGW_PRINTF_FORMAT
#        define QBN_PRINTF_FMT(STRING_INDEX, FIRST_TO_CHECK) __attribute__ ((format (__MINGW_PRINTF_FORMAT, STRING_INDEX, FIRST_TO_CHECK)))
#    else
#        define QBN_PRINTF_FMT(STRING_INDEX, FIRST_TO_CHECK) __attribute__ ((format (printf, STRING_INDEX, FIRST_TO_CHECK)))
#    endif // __MINGW_PRINTF_FORMAT
#else // TODO: implement QBN_PRINTF_FORMAT for MSVC
#    define QBN_PRINTF_FMT(STRING_INDEX, FIRST_TO_CHECK)
#endif

#ifndef QBN_MALLOC
#   define QBN_MALLOC(size) malloc(size)
#endif // QBN_MALLOC

#ifndef QBN_CALLOC
#   define QBN_CALLOC(n, size) calloc(n, size)
#endif // QBN_CALLOC

#ifndef QBN_FREE
#   define QBN_FREE(ptr) free(ptr)
#endif // QBN_FREE

#ifndef QBN_REALLOC
#   define QBN_REALLOC(ptr, size) realloc(ptr, size)
#endif // QBN_REALLOC

#ifndef QBN_REALLOCARRAY
#   define QBN_REALLOCARRAY(ptr, n, size) *reallocarray(ptr, n, size)
#endif // QBN_REALLOCARRAY

#define ANSI_MAGENTA "\033[035m"
#define ANSI_YELLOW  "\033[033m"
#define ANSI_BLUE    "\033[034m"
#define ANSI_GREEN   "\033[032m"
#define ANSI_RED     "\033[031m"
#define ANSI_RESET   "\033[0m"

typedef _Bool bool;
#ifndef true
#   define true 1
#endif
#ifndef false
#   define false 0
#endif

typedef float              f32;
typedef double             f64;
typedef char               s8;
typedef short              s16;
typedef int                s32;
typedef int                s32;
typedef long long          s64;
typedef unsigned char      u8;
typedef unsigned short     u16;
typedef unsigned int       u32;
typedef unsigned long long u64;

typedef struct {
    const char *data;
    u32         size;
} String_View;

typedef struct {
    u8  *data;
    u32 length;
    u32 size;
} String_Builder;

#ifdef QBN_VULKAN_UTILS
#   define VkDeviceSize(x) ((VkDeviceSize)x)
#endif // QBN_VULKAN_UTILS

#ifdef QBN_TIME_UTILS
typedef struct timespec Time_Spec;

#define timespec_elapsed_getf(start, end) \
    (f32(end.tv_sec - start.tv_sec) + f32(end.tv_nsec - start.tv_nsec) / 1000000000.0f)
#define timespec_seconds_getd(timespec) (f64(timespec.tv_sec) + f64(timespec.tv_nsec) / 1000000000.0)
#endif // QBN_TIME_UTILS

#define u8(x)  ((u8)(x))
#define u16(x) ((u16)(x))
#define u32(x) ((u32)(x))
#define u64(x) ((u64)(x))
#define s8(x)  ((s8)(x))
#define s16(x) ((s16)(x))
#define s32(x) ((s32)(x))
#define s64(x) ((s64)(x))
#define f32(x) ((f32)(x))
#define f64(x) ((f64)(x))

#define U8_MAX  (u8(~0))
#define U16_MAX (u16(~0))
#define U32_MAX (~0u)
#define U64_MAX (~0llu)
#define INVALID_INDEX_U32 U32_MAX
#define INVALID_INDEX_U64 U64_MAX

#define KIBIBYTE 1024
#define kibibytes(v) (v * KIBIBYTE)
#define mebibytes(v) (kibibytes(v) * 1024)
#define gibibytes(v) (mebibytes(v) * 1024)

#define KILOBYTE 1000
#define kilobytes(v) (v * KILOBYTE)
#define megabytes(v) (kilobytes(v) * 1000)
#define gigabytes(v) (megabytes(v) * 1000)

#ifdef NDEBUG
#include <stdint.h>
static_assert(UINT8_MAX == U8_MAX);
static_assert(UINT16_MAX == U16_MAX);
static_assert(UINT32_MAX == U32_MAX);
static_assert(UINT64_MAX == U64_MAX);
#endif

#define sqr(n) (n*n)
#define max(a, b) (((a)>(b))?(a):(b))
#define min(a, b) (((a)<(b))?(a):(b))
#define lerp(min, max, value) ((min)*(1-(value))+(max)*(value))

#define index_from_id(id) ((id)-1)
#define array_length(array) ((u32)(sizeof(array) / sizeof(array[0])))
#define unused(value) ((void)value)
#define implement(x) \
    do {                                                                       \
        fprintf(stderr, "%s:%d: Implementation needed\n", __FILE__, __LINE__); \
        abort();                                                               \
    } while (0)
#define panicf(fmt, ...)                                \
    do {                                                \
        fprintf(stderr, "%s:%d: ", __FILE__, __LINE__); \
        fprintf(stderr, fmt, ##__VA_ARGS__);            \
        fprintf(stderr, "\n");                          \
        abort();                                        \
    } while(0)
#define panic() panicf("Panic!")

// NOTE: taken from https://github.com/tsoding/nob.h
#ifndef DA_INIT_SIZE
#define DA_INIT_SIZE 64
#endif // DA_INIT_SIZE

#ifdef __cplusplus
#define decltype_cast(T) (decltype(T))
#else
#define decltype_cast(T)
#endif // __cplusplus

#define da_reserve(da, expected_size)                                       \
    do {                                                                    \
        if ((expected_size) > (da)->size) {                                 \
            if ((da)->size == 0) {                                          \
                (da)->size = DA_INIT_SIZE;                                  \
            }                                                               \
            while ((expected_size) > (da)->size) {                          \
                (da)->size *= 2;                                            \
            }                                                               \
            (da)->items = decltype_cast((da)->items)QBN_REALLOC((da)->items,\
                                        (da)->size * sizeof(*(da)->items)); \
            assert((da)->items != NULL && "No memory available");           \
        }                                                                   \
    } while (0)

// Append an item to a dynamic array
#define da_append(da, item)                  \
    do {                                     \
        da_reserve((da), (da)->length + 1);  \
        (da)->items[(da)->length++] = (item);\
    } while (0)

#define da_free(da) QBN_FREE((da).data)

// Append several items to a dynamic array
#define da_append_many(da, new_items, new_items_length)                                         \
    do {                                                                                        \
        da_reserve((da), (da)->length + (new_items_length));                                    \
        memcpy((da)->data + (da)->length, (new_items), (new_items_length)*sizeof(*(da)->data)); \
        (da)->length += (new_items_length);                                                     \
    } while (0)

#define da_resize(da, new_size)     \
    do {                            \
        da_reserve((da), new_size); \
        (da)->length = (new_size);  \
    } while (0)

#define da_pop(da) (da)->data[(assert((da)->length > 0), --(da)->length)]
#define da_first(da) (da)->data[(assert((da)->length > 0), 0)]
#define da_last(da) (da)->data[(assert((da)->length > 0), (da)->length-1)]
#define da_remove_unordered(da, i)                  \
    do {                                            \
        u64 j = (i);                                \
        assert(j < (da)->length);                   \
        (da)->data[j] = (da)->data[--(da)->length]; \
    } while(0)

#define da_foreach(type, it, da) for (type *it = (da)->data; it < (da)->data + (da)->length; ++it)
#define min(a,b) (((a)<(b))?(a):(b))
#define max(a,b) (((a)>(b))?(a):(b))
#define clamp(min, max, value) ((value)<(min)?(min):(value)>(max)?(max):(value))


static inline s16 clamp_s16(s16 min, s16 max, s16 value) {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

static inline u16 clamp_u16(u16 min, u16 max, u16 value) {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

static inline s8 clamp_s8(s8 min, s8 max, s8 value) {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

static inline u8 clamp_u8(u8 min, u8 max, u8 value) {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

static inline f64 clamp_f64(f64 min, f64 max, f64 value) {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

static inline s64 clamp_s64(s64 min, s64 max, s64 value) {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

static inline u64 clamp_u64(u64 min, u64 max, u64 value) {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

static inline f32 clamp_f32(f32 min, f32 max, f32 value) {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

static inline s32 clamp_s32(s32 min, s32 max, s32 value) {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

static inline u32 clamp_u32(u32 min, u32 max, u32 value) {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

static inline u32 array2d_index(u32 x, u32 y, u32 width) {
    return y * width + x;
}

/*
 * INFO:
 * hash functions that I borrowed from [https://github.com/tsoding/ht.h]
 */

static inline u64 djb2_hash(void const *data, u32 size) {
    const u8 *bytes = (const u8 *)data;
    u64 hash = 5381u;
    for (u64 i = 0; i < size; ++i) {
        hash = ((hash << 5) + hash) + u64(bytes[i]);
    }
    return hash;
}

static inline u64 fnv1a_hash(void const *data, u32 size) {
    const u8 *bytes = (const u8 *)data;
    u64 hash = 14695981039346656037u;
    for (u64 i = 0; i < size; ++i) {
        hash ^= u64(bytes[i]);
        hash *= 1099511628211u;
    }
    return (u64)hash;
}

static inline u64 fnv1_hash(void const *data, u32 size) {
    const u8 *bytes = (const u8 *)data;
    u64 hash = 14695981039346656037u;
    for (u64 i = 0; i < size; ++i) {
        hash *= 1099511628211u;
        hash ^= u64(bytes[i]);
    }
    return u64(hash);
}

static inline u64 sdbm_hash(void const *data, u32 size) {
    const u8 *bytes = (const u8 *)data;
    u64 hash = 0u;
    for (u64 i = 0; i < size; ++i) {
        hash = bytes[i] + (hash << 6) + (hash << 16) - hash;
    }
    return hash;
}

void string_builder_fmt(String_Builder *sb, const char *fmt, ...) QBN_PRINTF_FMT(2, 3);

#ifdef QBN_LOG_DISABLE
#  define debug_log(level, fmt, ...)
#  define debug_log_raw(level, fmt, ...)
#  define debug_assert(condition)
#  define debug_assertf(condition, fmt, ...)
#else

#ifndef log_supported_str
#define log_supported_str(supported)                    \
    (supported                                          \
    ? QBN_LOG_COLOR_GREEN"SUPPORTED"QBN_LOG_COLOR_CLEAR \
    : QBN_LOG_COLOR_RED"UNSUPPORTED"QBN_LOG_COLOR_CLEAR)
#endif // log_supported_str

#ifndef debug_log
#define debug_log(level, fmt, ...)                \
    do {                                          \
        debug_log_raw(level, fmt, ##__VA_ARGS__); \
        printf("\n");                             \
    } while (0)
#endif // debug_log

#ifndef debug_assert
#  define debug_assert(condition)                   \
    do {                                            \
        if (!(condition)) panicf("assertion error");\
    } while (0)
#endif // debug_assert

#ifndef debug_assertf
#  define debug_assertf(condition, fmt, ...)         \
    do {                                             \
        if (!(condition)) panicf(fmt, ##__VA_ARGS__);\
    } while (0)
#endif // debug_assertf


#ifdef QBN_ENABLE_LOG_COLORS
#   define QBN_LOG_COLOR_MAGENTA ANSI_MAGENTA
#   define QBN_LOG_COLOR_BLUE    ANSI_BLUE
#   define QBN_LOG_COLOR_YELLOW  ANSI_YELLOW
#   define QBN_LOG_COLOR_GREEN   ANSI_GREEN
#   define QBN_LOG_COLOR_RED     ANSI_RED
#   define QBN_LOG_COLOR_CLEAR   ANSI_RESET
#else
#   define QBN_LOG_COLOR_MAGENTA
#   define QBN_LOG_COLOR_BLUE
#   define QBN_LOG_COLOR_YELLOW
#   define QBN_LOG_COLOR_GREEN
#   define QBN_LOG_COLOR_RED
#   define QBN_LOG_COLOR_CLEAR
#endif

// NOTE: logging utility
typedef enum {
    LOG_SILENT,
    LOG_TRACE,
    LOG_INFO,
    LOG_WARN,
    LOG_ERROR,
    LOG_SUCCESS,
} Log_Level;

void debug_log_raw(Log_Level level, const char *fmt, ...) QBN_PRINTF_FMT(2, 3);;;
// void string_builder();
#endif

#endif // QBN_UTILS

#ifdef QBN_UTILS_IMPLEMENTATION
// void string_builder_fmt(String_Buirder *sb, const char *fmt, ...) {
//     unused(sb);
//     unused(fmt);
//     implement();
// }

#ifndef QBN_LOG_DISABLE
void debug_log_raw(Log_Level level, const char *fmt, ...) {
    if (level != LOG_SILENT) {
        printf("[");
        switch (level) {
            case LOG_TRACE: {
                printf(QBN_LOG_COLOR_MAGENTA"TRACE");
            } break;
            case LOG_INFO: {
                printf(QBN_LOG_COLOR_BLUE"INFO");
            } break;
            case LOG_WARN: {
                printf(QBN_LOG_COLOR_YELLOW"WARN");
            } break;
            case LOG_ERROR: {
                printf(QBN_LOG_COLOR_RED"ERROR");
            } break;
            case LOG_SUCCESS: {
                printf(QBN_LOG_COLOR_GREEN"SUCCESS");
            } break;
            default: panicf("Unreachable");
        }
        printf(QBN_LOG_COLOR_CLEAR"]: ");

    }
    va_list args;
    va_start(args, fmt);
    {
        vprintf(fmt, args);
    }
    va_end(args);
}
#endif // QBN_LOG_DISABLE


#endif // QBN_UTILS_IMPLEMENTATION

