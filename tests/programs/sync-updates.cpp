#if !__has_builtin(__sync_fetch_and_add) || !__has_builtin(__sync_add_and_fetch) || \
    !__has_builtin(__sync_fetch_and_sub) || !__has_builtin(__sync_sub_and_fetch) || \
    !__has_builtin(__sync_fetch_and_and) || !__has_builtin(__sync_and_and_fetch) || \
    !__has_builtin(__sync_fetch_and_xor) || !__has_builtin(__sync_xor_and_fetch) || \
    !__has_builtin(__sync_fetch_and_or) || !__has_builtin(__sync_or_and_fetch) || \
    !__has_builtin(__sync_fetch_and_nand) || !__has_builtin(__sync_nand_and_fetch)
#error GNU atomic updates missing
#endif
#if __has_builtin(__sync_fetch_and_mul) || __has_builtin(__sync_add_fetch) || \
    __has_builtin(__sync_fetch_and_add_and_fetch)
#error invalid atomic update
#endif

template<class T> bool arithmetic(volatile T *p, T limit, T wrapped) {
    *p = limit;
    if (__sync_fetch_and_add(p, 1) != limit || *p != wrapped) return false;
    if (__sync_fetch_and_sub(p, 1) != wrapped || *p != limit) return false;
    if (__sync_add_and_fetch(p, 1) != wrapped || *p != wrapped) return false;
    return __sync_sub_and_fetch(p, 1) == limit && *p == limit;
}

template<class T> bool bitwise(volatile T *p) {
    *p = 0x1e;
    if (__sync_fetch_and_and(p, 0x33) != 0x1e || *p != 0x12) return false;
    if (__sync_and_and_fetch(p, 0x0f) != 2 || *p != 2) return false;
    if (__sync_fetch_and_or(p, 0x10) != 2 || *p != 0x12) return false;
    if (__sync_or_and_fetch(p, 5) != 0x17 || *p != 0x17) return false;
    if (__sync_fetch_and_xor(p, 0x13) != 0x17 || *p != 4) return false;
    if (__sync_xor_and_fetch(p, 6) != 2 || *p != 2) return false;
    if (__sync_fetch_and_nand(p, 3) != 2 || *p != T(~2)) return false;
    return __sync_nand_and_fetch(p, 0x17) == T(~0x15) && *p == T(~0x15);
}

#ifdef TEST_THREADS
#include <thread>
volatile long count;
int calls;
void worker() {
    for (int i = 0; i < 4000; ++i)
        __sync_add_and_fetch(&count, __sync_fetch_and_add(&calls, 1) >= 0);
}
#endif

int main() {
    signed char c;
    unsigned short s;
    int i;
    long long l;
    if (!arithmetic<signed char>(&c, 127, -128) ||
        !arithmetic<unsigned short>(&s, 65535, 0) ||
        !arithmetic<int>(&i, 2147483647, -2147483647 - 1) ||
        !arithmetic<long long>(&l, 9223372036854775807LL, -9223372036854775807LL - 1))
        return 1;
    if (!bitwise(&c) || !bitwise(&s) || !bitwise(&i) || !bitwise(&l)) return 2;
    int values[3] = {3, 7, 4};
    int j = 0, n = 4, unused = 0;
    if (__sync_add_and_fetch(values + j++, n++, unused++) != 7) return 3;
    if (j != 1 || n != 5 || unused != 0 || values[0] != 7) return 4;
    int *ptr = values;
    if (__sync_fetch_and_add(&ptr, sizeof(int)) != values || *ptr != 7) return 5;
    if (__sync_add_and_fetch(&ptr, sizeof(int)) != values + 2 || *ptr != 4) return 6;
    if (__sync_sub_and_fetch(&ptr, sizeof(int) * 2) != values || *ptr != 7) return 7;
    if (__sync_fetch_and_and(&ptr, 0) != values || ptr != nullptr) return 8;
#ifdef TEST_THREADS
    std::thread a(worker), b(worker);
    a.join();
    b.join();
    if (count != 8000 || calls != 8000) return 9;
#endif
    return 42;
}
