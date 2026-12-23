/* cf-test
purpose = "Deduce an allocator-extended copy of a list."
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
  std::list<int> l{20, 22};
  std::list a(l, std::allocator<int>{});
  static_assert(std::is_same_v<decltype(a), std::list<int>>);
  return a.front() + a.back();
}
