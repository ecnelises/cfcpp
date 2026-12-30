#include <intrin.h>
#include <immintrin.h>

static_assert(sizeof(__m64) == 8 && alignof(__m64) == 8);
static_assert(sizeof(__m128) == 16 && alignof(__m128) == 16);
static_assert(sizeof(__m128d) == 16 && alignof(__m128d) == 16);
static_assert(sizeof(__m128i) == 16 && alignof(__m128i) == 16);
static_assert(sizeof(__m256) == 32 && alignof(__m256) == 32);
static_assert(sizeof(__m256d) == 32 && alignof(__m256d) == 32);
static_assert(sizeof(__m256i) == 32 && alignof(__m256i) == 32);
static_assert(sizeof(__m512) == 64 && alignof(__m512) == 64);
static_assert(sizeof(__m512d) == 64 && alignof(__m512d) == 64);
static_assert(sizeof(__m512i) == 64 && alignof(__m512i) == 64);

__declspec(noinline) __m128i increment(__m128i v) {
  for (int i = 0; i < 4; ++i)
    ++v.m128i_i32[i];
  return v;
}
__declspec(noinline) __m128d __vectorcall select(int index, __m128i v) {
  return {{double(v.m128i_i32[index]), double(v.m128i_i32[3])}};
}

int main() {
  __m128i input;
  for (int i = 0; i < 4; ++i)
    input.m128i_i32[i] = 18 + i;
  auto values = select(1, increment(input));
  if (input.m128i_i32[1] != 19 || values.m128d_f64[1] != 22)
    return 1;
  return int(values.m128d_f64[0] + values.m128d_f64[1]);
}
