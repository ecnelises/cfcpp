// Explicit object functions have ordinary function pointers. The first
// parameter has a distinct encoding even when its type repeats later.
namespace objects {
struct Pair {
  int left, right;
};
struct Wide {
  int x, y, z;
};
struct Counter {
  int n;
  int read(this const Counter &, int);
  int edit(this Counter &, int);
  int take(this Counter &&) noexcept;
  int copy(this Counter, Counter, Counter);
  int refs(this const Counter &, const Counter &, const Counter &);
  int operator()(this Counter, int);
  int operator[](this const Counter &, int);
  operator int(this Counter);
  Pair small(this Counter, Pair);
  Wide large(this const Counter &, Wide);
  template <class T> int total(this T &self, T &other, T &last) {
    return self.n + other.n + last.n;
  }
};
using Reader = int (*)(const Counter &, int);
using Mover = int (*)(Counter &&) noexcept;
extern Reader reader;
extern Mover mover;

#ifdef PROVIDER
template int Counter::total<Counter>(this Counter &, Counter &, Counter &);
int Counter::read(this const Counter &s, int v) { return s.n + v; }
int Counter::edit(this Counter &s, int v) { return s.n += v; }
int Counter::take(this Counter &&s) noexcept { return s.n; }
int Counter::copy(this Counter a, Counter b, Counter c) {
  a.n += b.n;
  return a.n + c.n;
}
int Counter::refs(this const Counter &a, const Counter &b, const Counter &c) {
  return a.n + b.n + c.n;
}
int Counter::operator()(this Counter a, int b) { return a.n + b; }
int Counter::operator[](this const Counter &a, int b) { return a.n - b; }
Counter::operator int(this Counter s) { return s.n; }
Pair Counter::small(this Counter s, Pair data) {
  data.right += s.n;
  return data;
}
Wide Counter::large(this const Counter &s, Wide data) {
  data.z += s.n;
  return data;
}
Reader reader = &Counter::read;
Mover mover = &Counter::take;
#else
extern template int Counter::total<Counter>(this Counter &, Counter &,
                                            Counter &);
#endif
} // namespace objects

#ifndef PROVIDER
int main() {
  using namespace objects;
  Counter a{10}, b{12}, c{20};
  if (a.read(32) != 42 || reader(a, 32) != 42 || reader != &Counter::read)
    return 1;
  if (mover(Counter{42}) != 42 || Counter{42}.take() != 42)
    return 2;
  if (a.copy(b, c) != 42 || a.refs(b, c) != 42 || a.n != 10)
    return 3;
  if (a.total(b, c) != 42)
    return 4;
  if (a(32) != 42 || a[8] != 2 || int(a) != 10)
    return 5;
  auto small = &Counter::small;
  auto large = &Counter::large;
  Pair p = small(a, {40, 2});
  Wide w = large(a, {1, 2, 32});
  if (p.left != 40 || p.right != 12 || w.x != 1 || w.y != 2 || w.z != 42)
    return 6;
  if (a.edit(32) != 42)
    return 7;
  return a.n;
}
#endif
