/* cf-test
purpose = "Reclaim constructed nodes when a later copy throws."
clauses = ["forward.list.cons"]
mode = "run"
result = 42
hosted = true
[cxx20]
clauses = ["forwardlist.cons"]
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
  X x(1);
  X::left = 2;
  try {
    std::forward_list<X> l(5, x);
    return 1;
  } catch (int) {
    return X::live == 1 ? 42 : 0;
  }
}
