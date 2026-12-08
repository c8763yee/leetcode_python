#include <limits.h>
#include <stdlib.h>

/* Branchless: -(comparison) is an all-zero or all-one mask. */
#undef abs
#define abs(x) \
    __extension__ ({ \
        __auto_type lc_value = +(x); \
        __typeof__(lc_value) lc_mask = -(lc_value < 0); \
        (lc_value ^ lc_mask) - lc_mask; \
    })

#define min(a, b) \
    __extension__ ({ \
        __auto_type lc_left = (a); \
        __auto_type lc_right = (b); \
        __typeof__(lc_left + lc_right) lc_x = lc_left, lc_y = lc_right; \
        lc_y ^ ((lc_x ^ lc_y) & -(lc_x < lc_y)); \
    })

#define max(a, b) \
    __extension__ ({ \
        __auto_type lc_left = (a); \
        __auto_type lc_right = (b); \
        __typeof__(lc_left + lc_right) lc_x = lc_left, lc_y = lc_right; \
        lc_y ^ ((lc_x ^ lc_y) & -(lc_x > lc_y)); \
    })

/* Bit indices are zero-based; GENMASK includes both endpoints. */
#define BITS_PER_LONG (sizeof(long) * CHAR_BIT)
#define BIT(bit) (1UL << (bit))
#define GENMASK(high, low) \
    ((~0UL << (low)) & (~0UL >> (BITS_PER_LONG - 1 - (high))))

#define set_bit(value, bit) ((value) |= BIT(bit))
#define clear_bit(value, bit) ((value) &= ~BIT(bit))
#define toggle_bit(value, bit) ((value) ^= BIT(bit))

#define sum(array, count) \
    __extension__ ({ \
        __typeof__(&(array)[0]) lc_sum_data = (array); \
        size_t lc_sum_count = (count); \
        __typeof__(lc_sum_data[0] + 0) lc_sum_total = 0; \
        for (size_t lc_sum_i = 0; lc_sum_i < lc_sum_count; ++lc_sum_i) \
            lc_sum_total += lc_sum_data[lc_sum_i]; \
        lc_sum_total; \
    })
