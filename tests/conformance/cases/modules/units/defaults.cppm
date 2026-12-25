export module defaults;
export namespace cfg {
struct Pair {
  int a = 10;
  int b = 32;
};
struct Config {
  int base = 20;
  unsigned flag : 3 = 5;
  int weights[2] = {1, 2};
  Pair pair = {10, 4};
  int *link = nullptr;
};
union Choice {
  int value = 42;
  long raw;
};
template <class T, int N = 5> struct Cell {
  T value;
  int count = N + 1;
  int tag{N};
};
template <class T, int N = 42> struct Lazy {
  T value{};
  int code = N;
};
template <class T, int N = 42> union Slot {
  T active;
  int fallback = N;
};
} // namespace cfg
