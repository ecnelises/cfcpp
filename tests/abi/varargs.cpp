// Compile this file twice. The two compilers exchange direct calls and
// partially consumed va_lists.
#ifdef __CFCPP__
#include <cstdarg>
using Args = std::va_list;
#define OWN(name) cf_##name
#define PEER(name) ref_##name
#else
#ifdef _MSC_VER
extern "C" int _fltused = 1; // no CRT in the freestanding image
#endif
#if defined(_MSC_VER) && !defined(__clang__)
#include <cstdarg>
using Args = std::va_list;
#else
using Args = __builtin_va_list;
#define va_start(a, n) __builtin_va_start(a, n)
#define va_arg(a, t) __builtin_va_arg(a, t)
#define va_copy(to, from) __builtin_va_copy(to, from)
#define va_end(a) __builtin_va_end(a)
#endif
#define OWN(name) ref_##name
#define PEER(name) cf_##name
#endif

#ifdef TEST_X64_WINDOWS_RECORDS
struct Byte {
  unsigned char value;
};
struct Short {
  short value;
};
struct Float {
  float value;
};
struct Odd {
  unsigned char value[3];
};
struct Pair {
  int x, y;
};
struct Large {
  int x, y, z;
};
#endif

#ifdef TEST_MINGW_CLASSES
#include "mingw_records.hpp"
#endif

extern "C" {
int PEER(read)(Args list);
int PEER(mixed)(double first, int count, ...);
int PEER(stack)(int, int, int, int, int, int, int, int, int, ...);
int PEER(call)();
#ifdef TEST_X64_WINDOWS_RECORDS
// Each side returns small and large aggregates as well as consuming them.
// Include a non-power-of-two size and an aggregate in a stack slot.
Pair PEER(small)(Byte, Short, Float, Odd, Pair);
Pair OWN(small)(Byte a, Short b, Float c, Odd d, Pair p) {
  return {p.x + a.value + int(c.value) + d.value[1],
          p.y + b.value + d.value[0] + d.value[2]};
}
Large PEER(large)(Large, Pair);
Large OWN(large)(Large v, Pair p) {
  v.x += p.x;
  v.z += p.y;
  return v;
}
int PEER(records)(int n, ...);
int OWN(records)(int n, ...) {
  Args list;
  va_start(list, n);
  int sum = 0;
  for (int i = 0; i < n; ++i) {
    Pair p = va_arg(list, Pair);
    Large q = va_arg(list, Large);
    sum += p.x + 2 * p.y + q.x + 2 * q.y + 3 * q.z;
  }
  va_end(list);
  return sum != 228;
}
#endif

int OWN(read)(Args list) {
  Args copy;
  va_copy(copy, list);
  int failures = 0;
  for (int i = 1; i <= 11; ++i) {
    if (va_arg(copy, int) != i * 3)
      ++failures;
    if (va_arg(copy, double) != i + 0.25)
      ++failures;
  }
  if (va_arg(copy, long long) != 0x13579BDF2468ACE0LL)
    ++failures;
  va_end(copy);
  return failures;
}
int OWN(mixed)(double first, int count, ...) {
  Args list;
  va_start(list, count);
  int failures = first != 7.25 || count != 11;
  if (va_arg(list, int) != -431)
    ++failures;
  if (va_arg(list, double) != -9.5)
    ++failures;
  failures += PEER(read)(list);
  // The other side only consumed its va_copy.
  failures += OWN(read)(list);
  va_end(list);
  return failures;
}
int OWN(stack)(int a, int b, int c, int d, int e, int f, int g, int h, int n,
               ...) {
  Args list;
  va_start(list, n);
  int sum = a + b + c + d + e + f + g + h + n;
  sum += va_arg(list, int);
  sum += int(va_arg(list, double));
  sum += *va_arg(list, int *);
  va_end(list);
  return sum != 78;
}
int OWN(call)() {
  int n = 12;
#ifdef TEST_MINGW_CLASSES
  if (OWN(class_calls)())
    return 4;
#endif
#ifdef TEST_X64_WINDOWS_RECORDS
  Pair p = PEER(small)(Byte{7}, Short{-3}, Float{4.5f}, Odd{{1, 2, 3}},
                       Pair{10, 11});
  if (p.x != 23 || p.y != 12)
    return 2;
  Large v{5, 8, 13};
  Large w = PEER(large)(v, p);
  if (w.x != 28 || w.y != 8 || w.z != 25 || v.x != 5 || v.z != 13)
    return 3;
  if (PEER(records)(3, Pair{1, 2}, Large{3, 4, 5}, Pair{6, 7}, Large{8, 9, 10},
                    Pair{11, 12}, Large{13, 14, 15}))
    return 1;
#endif
  return PEER(mixed)(7.25, 11, short(-431), -9.5f, 3, 1.25, 6, 2.25, 9, 3.25,
                     12, 4.25, 15, 5.25, 18, 6.25, 21, 7.25, 24, 8.25, 27, 9.25,
                     30, 10.25, 33, 11.25, 0x13579BDF2468ACE0LL) +
         PEER(stack)(1, 2, 3, 4, 5, 6, 7, 8, 9, char(10), 11.0f, &n);
}
}
#ifdef __CFCPP__
int main() {
  int a = cf_call();
  int b = ref_call();
  if (a || b)
    return (a ? 1 : 0) + (b ? 2 : 0);
  return 42;
}
#endif
