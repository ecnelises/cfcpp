/* cf-test
purpose = "Retain a set iterator across ownership transfer."
clauses = ["set.cons","container.requirements.general"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
#include <iterator>
#include <utility>
int main() {
  std::set<int> a{20, 22};
  auto p = a.begin();
  auto b = std::move(a);
  std::set<int> c{1};
  c = std::move(b);
  return p == c.begin() ? *p + *std::next(p) : 0;
}
