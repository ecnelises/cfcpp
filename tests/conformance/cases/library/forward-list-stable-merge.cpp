/* cf-test
purpose = "Order equivalent destination elements before source elements."
clauses = ["forward.list.ops"]
mode = "run"
result = 42
hosted = true
[cxx20]
clauses = ["forwardlist.ops"]
*/
#include <forward_list>
#include <iterator>
#include <type_traits>
#include <utility>
struct X {
  int key, id;
};
int main() {
  std::forward_list<X> a{{1, 20}, {2, 0}}, b{{1, 22}, {3, 0}};
  auto p = b.begin();
  a.merge(b, [](const X &x, const X &y) { return x.key < y.key; });
  return p == std::next(a.begin()) && b.empty() ? a.front().id + p->id : 1;
}
