/* cf-test
purpose = "Preserve iterators across moves with equal allocators."
clauses = ["list.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <list>
#include <iterator>
#include <type_traits>
#include <utility>
int main() {
  std::list<int> l{20, 22};
  auto p = l.begin();
  auto x = std::move(l);
  std::list<int> y{3};
  y = std::move(x);
  return p == y.begin() && y.size() == 2 ? *p + y.back() : 1;
}
