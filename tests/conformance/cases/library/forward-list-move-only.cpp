/* cf-test
purpose = "Maintain exclusive ownership across a forward list move."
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
  std::forward_list<std::unique_ptr<int>> xs;
  xs.push_front(std::make_unique<int>(20));
  xs.emplace_front(new int(22));
  auto y = std::move(xs);
  return *y.front() + **std::next(y.begin());
}
