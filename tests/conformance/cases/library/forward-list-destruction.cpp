/* cf-test
purpose = "Balance construction and destruction on removal and scope exit."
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
  static inline int live = 0;
  int n;
  X(int v) : n(v) { ++live; }
  ~X() { --live; }
};
int main() {
  int n = 0;
  {
    std::forward_list<X> x;
    x.emplace_front(20);
    x.emplace_front(22);
    if (X::live != 2)
      return 1;
    n = x.front().n;
    x.pop_front();
    if (X::live != 1)
      return 2;
    n += x.front().n;
  }
  return X::live ? 0 : n;
}
