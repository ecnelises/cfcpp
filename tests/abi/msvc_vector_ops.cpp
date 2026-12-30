#include <immintrin.h>
#include <intrin.h>

extern "C" __declspec(dllimport) int __stdcall
IsProcessorFeaturePresent(unsigned long);

bool scan() {
  unsigned long bit = 0;
  if (_BitScanForward(&bit, 0) || _BitScanReverse(&bit, 0) ||
      _BitScanForward64(&bit, 0) || _BitScanReverse64(&bit, 0))
    return false;
  for (unsigned k = 0; k < 64; ++k) {
    auto x = 1ULL << k;
    if (!_BitScanReverse64(&bit, x | 1) || bit != k ||
        !_BitScanForward64(&bit, x | (1ULL << 63)) || bit != k)
      return false;
    if (k < 32 &&
        (!_BitScanForward(&bit, unsigned(x) | 0x80000000u) || bit != k ||
         !_BitScanReverse(&bit, unsigned(x) | 1u) || bit != k))
      return false;
  }
  return true;
}

bool narrow() {
  unsigned char buf[19]{};
  auto p = reinterpret_cast<__m128i *>(buf + 1);
  for (unsigned k = 0; k < 16; ++k) {
    buf[k + 1] = 0x80;
    auto v = _mm_loadu_si128(p);
    if (unsigned(_mm_movemask_epi8(v)) != (1u << k))
      return false;
    buf[k + 1] = 0;
  }
  auto v = _mm_set1_epi16(0x1234);
  _mm_storeu_si128(p, v);
  if (buf[0] || buf[17] || buf[1] != 0x34 || buf[16] != 0x12)
    return false;
  auto lo = _mm_loadl_epi64(p);
  if (_mm_movemask_epi8(_mm_cmpeq_epi16(v, lo)) != 255)
    return false;
  _mm_storel_epi64(p, _mm_setzero_si128());
  if (buf[8] || buf[9] != 0x34 || buf[16] != 0x12)
    return false;
  if (_mm_movemask_epi8(_mm_cmpeq_epi8(_mm_set1_epi8(-1), _mm_set1_epi8(-1))) !=
      65535)
    return false;
  auto word = _mm_cvtsi32_si128(-1);
  if (_mm_movemask_epi8(word) != 15 || _mm_cvtsi128_si32(word) != -1)
    return false;
  auto value = _mm_cvtsi64_si128(-42LL);
  if (_mm_cvtsi128_si64(value) != -42 || _mm_movemask_epi8(value) != 255)
    return false;
  return _mm_movemask_epi8(_mm_cmpeq_epi32(_mm_set1_epi32(-1), word)) == 15;
}

// Keep AVX2 instructions out of the caller in a baseline cl build.
__declspec(noinline) bool wide() {
  unsigned char buf[35]{};
  auto p = reinterpret_cast<__m256i *>(buf + 1);
  for (unsigned k = 0; k < 32; ++k) {
    buf[k + 1] = 0xff;
    auto v = _mm256_loadu_si256(p);
    if (unsigned(_mm256_movemask_epi8(v)) != (1u << k))
      return false;
    buf[k + 1] = 0;
  }
  auto word = _mm_cvtsi32_si128(0x1234);
  auto repeated = _mm256_broadcastw_epi16(word);
  _mm256_storeu_si256(p, repeated);
  if (buf[0] || buf[33] || buf[1] != 0x34 || buf[32] != 0x12)
    return false;
  buf[20] = 1;
  auto bits =
      _mm256_cmpeq_epi16(_mm256_loadu_si256(p), _mm256_set1_epi16(0x1234));
  if (unsigned(_mm256_movemask_epi8(bits)) != ~(3u << 18))
    return false;
  if (_mm256_movemask_epi8(_mm256_cmpeq_epi32(_mm256_broadcastd_epi32(word),
                                              _mm256_set1_epi32(0x1234))) != -1)
    return false;
  auto bytes = _mm256_broadcastb_epi8(word);
  if (_mm256_movemask_epi8(_mm256_cmpeq_epi8(bytes, _mm256_set1_epi8(0x34))) !=
      -1)
    return false;
  auto longs = _mm256_broadcastq_epi64(_mm_cvtsi64_si128(-42));
  return _mm256_movemask_epi8(
             _mm256_cmpeq_epi64(longs, _mm256_set1_epi64x(-42))) == -1 &&
         !_mm256_movemask_epi8(_mm256_setzero_si256());
}

int main() {
  if (!scan())
    return 1;
  if (!narrow())
    return 2;
  // PF_AVX2_INSTRUCTIONS_AVAILABLE
  if (IsProcessorFeaturePresent(40) && !wide())
    return 3;
  return 42;
}
