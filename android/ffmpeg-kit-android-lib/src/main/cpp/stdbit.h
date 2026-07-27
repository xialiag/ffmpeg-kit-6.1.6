#ifndef _COMPAT_STDBIT_H
#define _COMPAT_STDBIT_H

/* Compatibility header for C23 <stdbit.h> - provides bit manipulation functions
   using GCC/Clang builtins for compilers that don't support C23 yet */

#include <stdint.h>

static inline int stdc_count_ones(unsigned int x) {
    return __builtin_popcount(x);
}

static inline int stdc_count_ones_ul(unsigned long x) {
    return __builtin_popcountl(x);
}

static inline int stdc_count_ones_ull(unsigned long long x) {
    return __builtin_popcountll(x);
}

static inline int stdc_trailing_zeros(unsigned int x) {
    return x ? __builtin_ctz(x) : (int)(sizeof(unsigned int) * 8);
}

static inline int stdc_trailing_zeros_ul(unsigned long x) {
    return x ? __builtin_ctzl(x) : (int)(sizeof(unsigned long) * 8);
}

static inline int stdc_trailing_zeros_ull(unsigned long long x) {
    return x ? __builtin_ctzll(x) : (int)(sizeof(unsigned long long) * 8);
}

static inline int stdc_leading_zeros(unsigned int x) {
    return x ? __builtin_clz(x) : (int)(sizeof(unsigned int) * 8);
}

static inline int stdc_leading_zeros_ul(unsigned long x) {
    return x ? __builtin_clzl(x) : (int)(sizeof(unsigned long) * 8);
}

static inline int stdc_leading_zeros_ull(unsigned long long x) {
    return x ? __builtin_clzll(x) : (int)(sizeof(unsigned long long) * 8);
}

#endif /* _COMPAT_STDBIT_H */
