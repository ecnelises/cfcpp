/* cf-test
purpose = "Deduce a forward list from a count and value."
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
#include <memory>
int main() {
  std::forward_list l(3, 14);
  static_assert(std::is_same_v<decltype(l), std::forward_list<int>>);
  return std::distance(l.begin(), l.end()) * l.front();
}
