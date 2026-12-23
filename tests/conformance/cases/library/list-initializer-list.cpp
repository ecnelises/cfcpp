/* cf-test
purpose = "Initialize a list and verify its cardinality."
clauses = ["list.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <list>
#include <iterator>
#include <type_traits>
#include <utility>
int main() {
  std::list<int> l{20, 22};
  return l.size() == 2 ? l.front() + l.back() : 1;
}
