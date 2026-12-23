/* cf-test
purpose = "Emplace an immovable value directly into a node."
clauses = ["list.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <list>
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
  std::list<X> l;
  l.emplace_back(20);
  auto p = l.emplace(l.begin(), 22);
  return p->n + l.back().n;
}
