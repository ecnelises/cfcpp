/* cf-test
purpose = "Erase a single repeated key during constant evaluation."
clauses = ["multiset.overview"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <set>
constexpr int f() {
  std::multiset<int> s{22, 22, 20};
  s.erase(s.find(22));
  auto p = s.equal_range(22);
  return *p.first + *s.begin();
}
static_assert(f() == 42);
int main() { return f(); }
