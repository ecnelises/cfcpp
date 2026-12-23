/* cf-test
purpose = "Rebalance after insertion and removal during constant evaluation."
clauses = ["associative.reqmts"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <set>
constexpr int f() {
  std::set<int> s;
  int a[] = {16, 31, 20, 12, 35, 22, 40, 3, 6, 25};
  s.insert(a, a + 10);
  s.erase(16);
  s.erase(31);
  return *s.lower_bound(18) + *s.upper_bound(20);
}
static_assert(f() == 42);
int main() { return f(); }
