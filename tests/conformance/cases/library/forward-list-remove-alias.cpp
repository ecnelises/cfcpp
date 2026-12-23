/* cf-test
purpose = "Remove matching values when the argument denotes the first matching element."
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
  std::forward_list<int> l{1, 20, 1, 22};
  auto n = l.remove(l.front());
  return n == 2 ? l.front() + *std::next(l.begin()) : 1;
}
