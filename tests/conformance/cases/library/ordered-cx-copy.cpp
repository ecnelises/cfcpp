/* cf-test
purpose = "Copy and move a set during constant evaluation."
clauses = ["set.cons"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <set>
#include <utility>
constexpr int f() {
  std::set<int> s{22, 20};
  auto t = s;
  s.clear();
  s = std::move(t);
  return *s.begin() + *s.rbegin();
}
static_assert(f() == 42);
int main() { return f(); }
