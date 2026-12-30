// Compare two implementations in the same process. No fixed vendor or
// feature mask is required, and no processor data is written to the log.
#include <intrin.h>
#ifdef PROVIDER
void query(int *out, int leaf, int subleaf) {
  if (subleaf < 0)
    __cpuid(out, leaf);
  else
    __cpuidex(out, leaf, subleaf);
}
#else
void query(int *, int, int);
bool same(int leaf, int subleaf) {
  int a[6] = {33, 0, 0, 0, 0, 91}, b[4] = {};
  query(a + 1, leaf, subleaf);
  __cpuidex(b, leaf, subleaf < 0 ? 0 : subleaf);
  for (int i = 0; i < 4; ++i)
    if (a[i + 1] != b[i])
      return false;
  return a[0] == 33 && a[5] == 91;
}
int main() {
  int limits[4];
  __cpuid(limits, 0);
  if (!same(0, -1) || !same(0, 0) || !same(static_cast<int>(0x80000000u), -1))
    return 1;
  if (limits[0] >= 7 && (!same(7, -1) || !same(7, 0) || !same(7, 1)))
    return 2;
  return 42;
}
#endif
