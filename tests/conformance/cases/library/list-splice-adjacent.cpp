/* cf-test
purpose = "Do nothing for either adjacent position in a single-node splice."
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
  std::list<int> a{20, 22};
  auto p = a.begin();
  a.splice(p, a, p);
  a.splice(std::next(p), a, p);
  return p == a.begin() && a.size() == 2 ? *p + a.back() : 1;
}
