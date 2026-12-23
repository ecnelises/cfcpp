/* cf-test
purpose = "Transfer all nodes before the destination sentinel."
clauses = ["list.ops"]
mode = "run"
result = 42
hosted = true
*/
#include <list>
#include <iterator>
#include <type_traits>
#include <utility>
int main() {
  std::list<int> a{20}, b{22};
  a.splice(a.end(), b);
  return a.size() == 2 && b.empty() ? a.front() + a.back() : 1;
}
