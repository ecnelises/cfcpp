/* cf-test
purpose = "Deduce from an element count and a non-iterator value."
clauses = ["list.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <list>
#include <iterator>
#include <type_traits>
#include <utility>
#include <memory>
int main() {
  std::list l(3, 14);
  static_assert(std::is_same_v<decltype(l), std::list<int>>);
  return l.size() * l.front();
}
