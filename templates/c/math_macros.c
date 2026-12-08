#include <limits.h>
#include <stdlib.h>

/* Match the unsigned type to the width of the promoted integer. */
#define LC_MATH_UNSIGNED_ZERO(value) \
    _Generic((value), int: 0u, unsigned int: 0u, \
             long: 0ul, unsigned long: 0ul, \
             long long: 0ull, unsigned long long: 0ull)

#define LC_MATH_SIGNED(value) \
    _Generic((value), int: 1, long: 1, long long: 1, default: 0)

#undef abs
#define abs(x) \
    __extension__ ({ \
        __typeof__(+(x)) lc_abs_value = (x); \
        __typeof__(LC_MATH_UNSIGNED_ZERO(lc_abs_value)) lc_abs_bits = \
            lc_abs_value; \
        __typeof__(lc_abs_bits) lc_abs_mask = 0u - \
            ((lc_abs_bits >> (sizeof(lc_abs_bits) * CHAR_BIT - 1)) & \
             LC_MATH_SIGNED(lc_abs_value)); \
        (__typeof__(lc_abs_value))((lc_abs_bits ^ lc_abs_mask) - lc_abs_mask); \
    })

/* Flip the sign bit for signed ordering, then use the subtraction borrow. */
#define LC_MATH_MINMAX(a, b, take_max) \
    __extension__ ({ \
        __typeof__(a) lc_mm_left = (a); \
        __typeof__(b) lc_mm_right = (b); \
        typedef __typeof__(lc_mm_left + lc_mm_right) lc_mm_result; \
        typedef __typeof__(LC_MATH_UNSIGNED_ZERO((lc_mm_result)0)) lc_mm_uint; \
        lc_mm_uint lc_mm_left_bits = lc_mm_left; \
        lc_mm_uint lc_mm_right_bits = lc_mm_right; \
        enum { lc_mm_shift = sizeof(lc_mm_uint) * CHAR_BIT - 1 }; \
        lc_mm_uint lc_mm_sign = \
            (lc_mm_uint)LC_MATH_SIGNED((lc_mm_result)0) << lc_mm_shift; \
        lc_mm_uint lc_mm_x = lc_mm_left_bits ^ lc_mm_sign; \
        lc_mm_uint lc_mm_y = lc_mm_right_bits ^ lc_mm_sign; \
        lc_mm_uint lc_mm_borrow = \
            ((~lc_mm_x & lc_mm_y) | \
             (~(lc_mm_x ^ lc_mm_y) & (lc_mm_x - lc_mm_y))) >> lc_mm_shift; \
        lc_mm_uint lc_mm_mask = 0u - (lc_mm_borrow ^ (take_max)); \
        (lc_mm_result)((lc_mm_left_bits & lc_mm_mask) | \
                       (lc_mm_right_bits & ~lc_mm_mask)); \
    })

#define min(a, b) LC_MATH_MINMAX(a, b, 0)
#define max(a, b) LC_MATH_MINMAX(a, b, 1)

#define sum(array, count) \
    __extension__ ({ \
        __typeof__(&(array)[0]) lc_sum_data = (array); \
        size_t lc_sum_count = (count); \
        __typeof__(lc_sum_data[0] + 0) lc_sum_total = 0; \
        for (size_t lc_sum_i = 0; lc_sum_i < lc_sum_count; ++lc_sum_i) \
            lc_sum_total += lc_sum_data[lc_sum_i]; \
        lc_sum_total; \
    })
