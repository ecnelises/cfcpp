/* cf-test
purpose = "Preserve forward iterators across moves with equal allocators."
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
int main() {
  std::forward_list<int> l{20, 22};
  auto p = l.begin();
  auto x = std::move(l);
  std::forward_list<int> y{1};
  y = std::move(x);
  return p == y.begin() ? *p + *std::next(p) : 1;
}
