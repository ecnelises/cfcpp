/* cf-test
purpose = "Change an extracted set value in constant evaluation."
clauses = ["container.node.observers"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <set>
#include <utility>
constexpr int f() {
  std::set<int> s{9, 20};
  auto n = s.extract(9);
  n.value() = 22;
  auto r = s.insert(std::move(n));
  return r.inserted ? *r.position + *s.begin() : 0;
}
static_assert(f() == 42);
int main() { return f(); }
