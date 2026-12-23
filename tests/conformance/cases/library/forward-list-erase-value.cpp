/* cf-test
purpose = "Remove a heterogeneously comparable value by nonmember erase."
clauses = ["forward.list.erasure"]
mode = "run"
result = 42
hosted = true
*/
#include <forward_list>
#include <iterator>
#include <type_traits>
#include <utility>
int main() {
  std::forward_list<int> l{20, 1, 1, 22};
  auto n = std::erase(l, 1L);
  return n == 2 ? l.front() + *std::next(l.begin()) : 1;
}
