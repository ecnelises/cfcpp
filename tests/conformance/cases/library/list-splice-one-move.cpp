/* cf-test
purpose = "Transfer a node from an rvalue source before begin."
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
  std::list<int> a{22}, b{2, 20};
  auto p = std::next(b.begin());
  a.splice(a.begin(), std::move(b), p);
  return p == a.begin() && b.size() == 1 ? *p + a.back() : 0;
}
