#include <stdarg.h>
#include <stdio.h>
struct Pair {
  int a, b;
};
struct Triple {
  int a, b, c;
};
int consume(va_list args) {
  Pair p = va_arg(args, Pair);
  Triple t = va_arg(args, Triple);
  return p.a + p.b + t.a + t.b + t.c;
}
int numeric(int first, ...) {
  va_list args;
  va_start(args, first);
  int n = va_arg(args, int);
  double d = va_arg(args, double);
  va_list copy;
  va_copy(copy, args);
  int a = consume(args);
  int b = consume(copy);
  va_end(copy);
  va_end(args);
  return a == b ? first + n + int(d) + a : -1;
}
int overflow(int a, int b, int c, int d, int e, ...) {
  va_list args;
  va_start(args, e);
  int n = va_arg(args, int);
  int m = va_arg(args, int);
  va_end(args);
  return a + b + c + d + e + n + m;
}
int main() {
  int result = numeric(2, 7, 3.0, Pair{4, 5}, Triple{6, 7, 8});
  if (result != 42)
    return 1;
  if (overflow(3, 4, 5, 6, 7, 8, 9) != 42)
    return 2;
  char str[32];
  if (snprintf(str, sizeof(str), "x=%d", result) != 4 || str[2] != '4' ||
      str[3] != '2' || str[4] != '\0')
    return 3;
  return result;
}
