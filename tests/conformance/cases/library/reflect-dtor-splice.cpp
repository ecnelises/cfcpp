/* cf-test
purpose = "Support decltype and C++26 splices in explicit destructor and pseudo-destructor calls, including template bases, typename/template prefixes, and reflection NTTP helpers."
clauses = ["expr.prim.id.dtor", "basic.splice"]
years = [26]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <meta>

struct S {
  int *count;
  constexpr S(int *c) : count(c) {}
  constexpr ~S() { *count += 1; }
};

template <class T> struct Box {
  int *count;
  T val;
  constexpr Box(int *c, T v) : count(c), val(v) {}
  constexpr ~Box() { *count += 10; }
};

template <auto R> constexpr void destroy_via(auto *p) { p->~[:R:](); }

constexpr int run_all() {
  int total = 0;
  std::allocator<S> a;
  S *p1 = a.allocate(1);
  std::construct_at(p1, &total);
  p1->~[:^^S:](); // +1
  a.deallocate(p1, 1);

  S *p2 = a.allocate(1);
  std::construct_at(p2, &total);
  p2->~typename [:^^S:](); // +1
  a.deallocate(p2, 1);

  S *p3 = a.allocate(1);
  std::construct_at(p3, &total);
  destroy_via<^^S>(p3); // +1
  a.deallocate(p3, 1);

  S *p4 = a.allocate(1);
  std::construct_at(p4, &total);
  S &r4 = *p4;
  r4.~[:^^S:](); // +1
  a.deallocate(p4, 1);

  S *p5 = a.allocate(1);
  std::construct_at(p5, &total);
  S s5(&total);
  p5->~decltype(s5)(); // +1 (+1 when s5 leaves scope)
  a.deallocate(p5, 1);

  std::allocator<Box<int>> ba;
  Box<int> *b1 = ba.allocate(1);
  std::construct_at(b1, &total, 5);
  b1->~[:^^Box:]<int>(); // +10
  ba.deallocate(b1, 1);

  Box<int> *b2 = ba.allocate(1);
  std::construct_at(b2, &total, 6);
  b2->~typename template [:^^Box:]<int>(); // +10
  ba.deallocate(b2, 1);

  int x = 16;
  int saved = x;
  x.~[:^^int:]();
  // s5 leaves scope after return; total so far is 25, +1 on return = 26 -> +16 = 42
  return total + saved + 1;
}

static_assert(run_all() == 42);

int main() { return run_all(); }
