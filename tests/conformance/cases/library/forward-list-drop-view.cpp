/* cf-test
purpose = "Traverse a dropped prefix of a forward list through a view."
clauses = ["forward.list.iter"]
mode = "run"
result = 42
hosted = true
[cxx20]
clauses = ["forwardlist.iter"]
*/
#include <forward_list>
#include <iterator>
#include <type_traits>
#include <utility>
#include <memory>
#include <ranges>
int main() {
  std::forward_list<int> l{2, 20, 22};
  auto r = l | std::views::drop(1);
  return *r.begin() + *std::next(r.begin());
}
