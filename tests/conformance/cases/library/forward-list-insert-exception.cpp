/* cf-test
purpose = "Roll back inserted elements and retain old iterators when the third copy throws."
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
  int n = 0;
  {
    std::forward_list<X> l;
    l.emplace_front(42);
    auto p = l.begin();
    X x(11);
    X::left = 3;
    try {
      l.insert_after(l.before_begin(), 5, x);
      return 1;
    } catch (int) {
      if (X::live != 2 || p != l.begin() || std::next(p) != l.end())
        return 2;
      n = p->n;
    }
  }
  return X::live ? 3 : n;
}
