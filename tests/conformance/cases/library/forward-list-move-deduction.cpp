/* cf-test
purpose = "Deduce an allocator-extended move of a forward list."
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
  std::forward_list<int> l{20, 22};
  std::forward_list a(std::move(l), std::allocator<int>{});
  static_assert(std::is_same_v<decltype(a), std::forward_list<int>>);
  return a.front() + *std::next(a.begin());
}
