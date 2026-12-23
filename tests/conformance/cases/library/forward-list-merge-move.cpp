/* cf-test
purpose = "Merge a descending rvalue source under a custom ordering."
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
int main() {
  std::forward_list<int> a{22, 3}, b{20};
  a.merge(std::move(b), [](int x, int y) { return x > y; });
  return b.empty() ? a.front() + *std::next(a.begin()) : 1;
}
