// Scalar translation validation inputs. Every argument is symbolic.
extern "C" {
unsigned select_word(unsigned a, unsigned b, bool pick) {
  unsigned word;
  if (pick)
    word = a + 0u;
  else
    word = b * 1u;
  return word ^ 0u;
}

int replaced(int x, int y) {
  int t = x + 3;
  t = y;
  return t;
}

int guarded_division(int x, int y) {
  if (!y)
    return 0;
  if (x == -2147483647 - 1 && y == -1)
    return x;
  return x / y + 0;
}

unsigned choose_mod(unsigned x, unsigned y) { return (x > y ? x : y) % 16u; }

int top(long x) { return int(x >> (sizeof(long) * 8 - 1)); }

unsigned common(unsigned x, unsigned y) {
  return ((x + y) ^ (x + y)) | (x & y);
}

int nested(bool a, bool b, int x, int y) {
  return a ? (b ? x : x + y) : (b ? y : x - y);
}

unsigned bits(unsigned x) {
  return __builtin_cfcpp_popcount(x) + __builtin_cfcpp_clz(x) +
         __builtin_cfcpp_ctz(x);
}

unsigned folded() {
  return __builtin_cfcpp_popcount(123u) + __builtin_cfcpp_clz(0u) +
         __builtin_cfcpp_ctz(16u);
}

bool narrow(long long x) { return static_cast<unsigned char>(x) != 0; }

long long extend(signed char x, unsigned char y) {
  return static_cast<long long>(x) + y;
}

int checked_add(int x, int y) {
  if (y > 0 && x > 2147483647 - y)
    __builtin_trap();
  if (y < 0 && x < (-2147483647 - 1) - y)
    __builtin_trap();
  return x + y;
}

void validate(bool ok) {
  if (!ok)
    __builtin_trap();
}

int twice(bool ok, int x) {
  validate(ok);
  return checked_add(x, x);
}

int chained(bool a, bool b, int x, int y) {
  return guarded_division(nested(a, b, x, y), replaced(x, y));
}
}
