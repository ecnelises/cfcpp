// Exercise classic algorithms with prefix-only iterators. A derived
// iterator that provides operator++() hides the base postfix overload.
#include <algorithm>

struct Cursor {
  int *p;
  constexpr Cursor operator++(int) {
    Cursor copy = *this;
    ++p;
    return copy;
  }
};
struct Input : Cursor {
  constexpr int &operator*() const { return *p; }
  constexpr Input &operator++() {
    ++p;
    return *this;
  }
  constexpr bool operator!=(const Input &other) const { return p != other.p; }
};
struct Output {
  int *p;
  constexpr int &operator*() const { return *p; }
  constexpr Output &operator++() {
    ++p;
    return *this;
  }
  constexpr bool operator!=(const Output &other) const { return p != other.p; }
};
struct Stream {
  int **pos;
  constexpr int operator*() const { return **pos; }
  constexpr Stream &operator++() {
    ++*pos;
    return *this;
  }
};

constexpr int verify() {
  int a[] = {1, 2, 3};
  int b[3] = {};
  Input begin{{a}}, end{{a + 3}};
  Output dst{b}, stop{b + 3};
  auto last = std::copy(begin, end, dst);
  if (last.p != stop.p || b[1] != 2 || b[2] != 3) return 1;
  auto pick = std::copy_if(begin, end, dst, [](int x) { return x != 2; });
  if (pick.p != b + 2 || b[0] != 1 || b[1] != 3) return 2;
  int *pos = a;
  auto n = std::copy_n(Stream{&pos}, 2, dst);
  if (pos != a + 1 || n.p != b + 2 || b[1] != 2) return 3;
  if (std::copy_n(Stream{&pos}, 0, dst).p != b || pos != a + 1) return 4;
  if (std::copy_n(Stream{&pos}, -1, dst).p != b || pos != a + 1) return 5;
  std::transform(begin, end, dst, [](int x) { return x + 1; });
  if (b[0] != 2 || b[2] != 4) return 6;
  std::transform(begin, end, begin, dst, [](int x, int y) { return x * y; });
  if (b[1] != 4 || b[2] != 9) return 7;
  std::generate(dst, stop, [] { return 17; });
  if (b[2] != 17) return 8;
  std::fill(dst, stop, 6);
  if (std::fill_n(dst, 2, 18).p != b + 2 || b[2] != 6) return 9;
  std::reverse_copy(a, a + 3, dst);
  if (b[0] != 3 || b[1] != 2 || b[2] != 1) return 10;
  return 42;
}
static_assert(verify() == 42);
int main() { return verify(); }
