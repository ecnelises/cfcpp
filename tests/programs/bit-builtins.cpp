#if !__has_builtin(__builtin_clz) || !__has_builtin(__builtin_ctzl) ||         \
    !__has_builtin(__builtin_popcountll) || !__has_builtin(__builtin_parity) || \
    !__has_builtin(__builtin_ffsll) || !__has_builtin(__builtin_clrsbl)
#error missing bit operation
#endif
#if __has_builtin(__builtin_clzlll) || __has_builtin(__builtin_cfcpp_clz)
#error unknown or private operation
#endif

using U = unsigned long long;
constexpr int word = 8 * sizeof(long);
static_assert(__is_same(decltype(__builtin_clzll(1)), int));
static_assert(__builtin_clz((unsigned char)1) == 31);
static_assert(__builtin_clzl(1) == word - 1);
static_assert(__builtin_clzll(0x100000000ULL) == 31);
static_assert(__builtin_ctz(12) == 2);
static_assert(__builtin_ctzl(16) == 4);
static_assert(__builtin_ctzll(1ULL << 63) == 63);
static_assert(__builtin_popcount(-1) == 32);
static_assert(__builtin_popcountl(~0UL) == word);
static_assert(__builtin_popcountll(~0ULL) == 64);
static_assert(__builtin_parity(7) == 1);
static_assert(__builtin_parityl(0) == 0);
static_assert(__builtin_parityll(0x100000001ULL) == 0);
static_assert(__builtin_ffs(0) == 0);
static_assert(__builtin_ffsl(-16) == 5);
static_assert(__builtin_ffsll(0x100000000LL) == 33);
static_assert(__builtin_clrsb(-1) == 31);
static_assert(__builtin_clrsbl(0) == word - 1);
static_assert(__builtin_clrsbll(-2) == 62);
static_assert(__builtin_clrsbll(-9223372036854775807LL - 1) == 0);

struct Number {
  int *calls;
  operator long long() {
    ++*calls;
    return -8;
  }
};
template<class T> int population(T value) {
  return __builtin_popcountll(value);
}

int main() {
  int n = 0;
  if (__builtin_clrsbll(Number{&n}) != 60 || n != 1)
    return 1;
  if (__builtin_ffsll(Number{&n}) != 4 || n != 2)
    return 2;
  volatile U source = (1ULL << 53) | 8;
  if (population(source) != 2 || __builtin_parityll(source) != 0)
    return 3;
  if (__builtin_clzll(source) != 10 || __builtin_ctzll(source) != 3)
    return 4;
  if (__builtin_clz(source) != 28 || __builtin_ffs(source) != 4)
    return 5;
  volatile long x = -16;
  if (__builtin_clrsbl(x) != word - 5 || __builtin_ctzl(x) != 4)
    return 6;
  volatile int zero = 0;
  return __builtin_ffs(zero) == 0 && __builtin_clrsb(zero) == 31 ? 42 : 7;
}
