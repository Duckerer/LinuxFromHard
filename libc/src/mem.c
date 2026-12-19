#include "lfhlibc.h"

void *memcpy(void *, const void *, size_t) __attribute__((alias("lfh_memcpy")));
void *memset(void *, int, size_t) __attribute__((alias("lfh_memset")));
void *memmove(void *, const void *, size_t) __attribute__((alias("lfh_memmove")));
int memcmp(const void *, const void *, size_t) __attribute__((alias("lfh_memcmp")));

size_t lfh_strlen(const char *s)
{
    const char *p = s;
    while (*p) ++p;
    return (size_t)(p - s);
}

int lfh_strcmp(const char *a, const char *b)
{
    while (*a && *a == *b) { ++a; ++b; }
    return (int)(unsigned char)*a - (int)(unsigned char)*b;
}

int lfh_strncmp(const char *a, const char *b, size_t n)
{
    while (n && *a && *a == *b) { ++a; ++b; --n; }
    if (!n) return 0;
    return (int)(unsigned char)*a - (int)(unsigned char)*b;
}

void *lfh_memcpy(void *dst, const void *src, size_t n)
{
    void *orig = dst;
    __asm__ volatile("cld; rep movsb"
                     : "+D"(dst), "+S"(src), "+c"(n)
                     :
                     : "memory");
    return orig;
}

void *lfh_memset(void *dst, int c, size_t n)
{
    void *orig = dst;
    __asm__ volatile("cld; rep stosb"
                     : "+D"(dst), "+c"(n)
                     : "a"((u8)c)
                     : "memory");
    return orig;
}

void *lfh_memmove(void *dst, const void *src, size_t n)
{
    void *orig = dst;
    if (dst < src) {
        __asm__ volatile("cld; rep movsb"
                         : "+D"(dst), "+S"(src), "+c"(n)
                         :
                         : "memory");
    } else {
        dst = (char *)dst + n - 1;
        src = (const char *)src + n - 1;
        __asm__ volatile("std; rep movsb; cld"
                         : "+D"(dst), "+S"(src), "+c"(n)
                         :
                         : "memory");
    }
    return orig;
}

int lfh_memcmp(const void *a, const void *b, size_t n)
{
    const u8 *x = a, *y = b;
    for (size_t i = 0; i < n; ++i) {
        if (x[i] != y[i]) return (int)x[i] - (int)y[i];
    }
    return 0;
}
