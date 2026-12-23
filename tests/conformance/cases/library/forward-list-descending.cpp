/* cf-test
purpose = "Apply an explicit descending ordering without moving nodes."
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
  std::forward_list<int> l{20, 10, 1, 22};
  auto p = l.begin();
  l.sort([](int x, int y) { return x > y; });
  return std::next(l.begin()) == p ? *p + l.front() : 1;
}
