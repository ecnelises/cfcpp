/* cf-test
purpose = "Copy exactly once per inserted element and destroy exactly once per erased element."
clauses = ["forward.list.modifiers"]
mode = "run"
result = 42
hosted = true
[cxx20]
clauses = ["forwardlist.modifiers"]
*/
#include <forward_list>
#include <iterator>
#include <type_traits>
#include <utility>
struct X {
  static inline int live = 0, left = 100, copies = 0;
  int n;
  X(int i) : n(i) { ++live; }
  X(const X &other) : n(other.n) {
    if (--left == 0)
      throw 1;
    ++live;
    ++copies;
  }
  ~X() { --live; }
};
int main() {
  std::forward_list<X> l;
  X x(42);
  l.insert_after(l.before_begin(), 5, x);
  if (X::copies != 5 || X::live != 6)
    return 1;
  l.pop_front();
  if (X::live != 5)
    return 2;
  auto i = l.begin();
  l.reverse();
  l.sort([](const X &a, const X &b) { return a.n < b.n; });
  return X::copies == 5 && X::live == 5 ? i->n : 3;
}
