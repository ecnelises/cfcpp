/* cf-test
purpose = "Emplace an immovable value after the first element."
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
  int n;
  explicit X(int v) : n(v) {}
  X(const X &) = delete;
  X(X &&) = delete;
};
int main() {
  std::forward_list<X> l;
  l.emplace_front(20);
  auto p = l.emplace_after(l.begin(), 22);
  return p->n + l.front().n;
}
