// Link every width even on a host without AVX-512. The test driver
// requests execution only for widths supported by the CPU and OS.

union __declspec(intrin_type) __declspec(align(32)) __m256i {
  int lane[8];
};
struct Pair256 {
  __m256i a, b;
};

__m256i shift256(int, __m256i);
Pair256 __vectorcall mix256(Pair256, int, __m256i);
int __vectorcall aligned256(int, __m256i);

#ifdef PROVIDER
__m256i shift256(int n, __m256i value) {
  for (int i = 0; i < 8; ++i)
    value.lane[i] += n + i;
  return value;
}
Pair256 __vectorcall mix256(Pair256 pair, int n, __m256i v) {
  pair.a.lane[7] += v.lane[7] + n;
  pair.b.lane[0] += v.lane[0];
  return pair;
}
int __vectorcall aligned256(int n, __m256i v) {
  auto p = reinterpret_cast<unsigned long long>(&v);
  return int(p % 32) + v.lane[7] + n;
}
#else
__declspec(noinline) int check256() {
  __m256i x{};
  for (int i = 0; i < 8; ++i)
    x.lane[i] = i + 1;
  __m256i t = shift256(3, x);
  for (int i = 0; i < 8; ++i)
    if (t.lane[i] != 2 * i + 4 || x.lane[i] != i + 1)
      return 1;
  Pair256 p{x, t};
  Pair256 result = mix256(p, 7, x);
  if (result.a.lane[7] != 23 || result.b.lane[0] != 5 ||
      result.a.lane[0] != 1 || result.b.lane[7] != 18)
    return 2;
  if (aligned256(4, x) != 12)
    return 3;
  return 0;
}
#endif

union __declspec(intrin_type) __declspec(align(64)) __m512i {
  int lane[16];
};
struct Pair512 {
  __m512i a, b;
};

__m512i shift512(int, __m512i);
Pair512 __vectorcall mix512(Pair512, int, __m512i);
int __vectorcall aligned512(int, __m512i);

#ifdef PROVIDER
__m512i shift512(int n, __m512i value) {
  for (int i = 0; i < 16; ++i)
    value.lane[i] += n + i;
  return value;
}
Pair512 __vectorcall mix512(Pair512 pair, int n, __m512i v) {
  pair.a.lane[15] += v.lane[15] + n;
  pair.b.lane[0] += v.lane[0];
  return pair;
}
int __vectorcall aligned512(int n, __m512i v) {
  auto p = reinterpret_cast<unsigned long long>(&v);
  return int(p % 64) + v.lane[15] + n;
}
#else
__declspec(noinline) int check512() {
  __m512i x{};
  for (int i = 0; i < 16; ++i)
    x.lane[i] = i + 1;
  __m512i t = shift512(3, x);
  for (int i = 0; i < 16; ++i)
    if (t.lane[i] != 2 * i + 4 || x.lane[i] != i + 1)
      return 1;
  Pair512 p{x, t};
  Pair512 result = mix512(p, 7, x);
  if (result.a.lane[15] != 39 || result.b.lane[0] != 5 ||
      result.a.lane[0] != 1 || result.b.lane[15] != 34)
    return 2;
  if (aligned512(4, x) != 20)
    return 3;
  return 0;
}
#endif

#ifndef PROVIDER
int main(int argc, char **) {
  if (argc > 1) {
    int error = check256();
    if (error)
      return 10 + error;
  }
  if (argc > 2) {
    int error = check512();
    if (error)
      return 20 + error;
  }
  return 42;
}
#endif
