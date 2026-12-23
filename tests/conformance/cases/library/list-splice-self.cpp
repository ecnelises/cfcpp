/* cf-test
purpose = "Move a suffix within one list without changing its size."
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
  std::list<int> a{1, 2, 20, 22};
  auto p = std::next(a.begin(), 2);
  a.splice(a.begin(), a, p, a.end());
  return p == a.begin() && a.size() == 4 ? *p + *std::next(p) : 1;
}
