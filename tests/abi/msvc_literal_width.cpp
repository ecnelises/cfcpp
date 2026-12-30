#if 0xFFi8 != -1 || 32768i16 != -32768 || 0xffffui16 != 65535 ||               \
    0xFFFFFFFFi32 != -1
#error Incorrect signed preprocessor values
#endif
#if 256UI8 || 65536Ui16 || 4294967296uI32 || 0xffffffffffffffffi64 != -1
#error Incorrect truncation
#endif
#if 18446744073709551615ui64 < 9223372036854775808ui64
#error Incorrect unsigned ordering
#endif
template <class T, class U> constexpr bool same = false;
template <class T> constexpr bool same<T, T> = true;
static_assert(same<decltype(1i8), char> && same<decltype(1UI8), unsigned char>);
static_assert(same<decltype(1i16), short> &&
              same<decltype(1uI16), unsigned short>);
static_assert(same<decltype(1I32), int> && same<decltype(1Ui32), unsigned int>);
static_assert(same<decltype(1i64), long long> &&
              same<decltype(1ui64), unsigned long long>);
static_assert(255i8 == -1 && 65535I16 == -1 && 0xFFFFFFFFi32 == -1);
static_assert(256i8 == 0 && 65536ui16 == 0 && 0x100000000ui32 == 0);
static_assert(128i8 == -128 && 0x80000000i32 == -2147483647 - 1);
static_assert(18446744073709551615i64 == -1 && 9223372036854775808ui64 > 0);
static_assert(0b1111ui8 == 15 && 0255i16 == 173 && 0x4'2i32 == 66);
template <auto N = 0xffffi16> struct entry {
  static constexpr auto value = N;
  static constexpr int offset = N + 2'0ui64;
};
static_assert(entry<>::value == -1 && entry<>::offset == 19);
template <int N, int M = N + 0xFFi8> int pick() { return M; }
constexpr unsigned long long operator""_i64(unsigned long long n) {
  return n + 1;
}
int main() { return pick<42>() + 0_i64; }
