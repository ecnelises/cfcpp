/* cf-test
purpose = "Empty the source after whole-list rvalue splice."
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
  std::list<int> a{10}, b{20, 22};
  auto i = b.begin();
  a.splice(a.begin(), std::move(b));
  return i == a.begin() && b.empty() ? *i + *std::next(i) : 1;
}
