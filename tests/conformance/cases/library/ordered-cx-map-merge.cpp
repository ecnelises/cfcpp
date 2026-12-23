/* cf-test
purpose = "Merge a multimap into a map in a constant expression."
clauses = ["associative.reqmts"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <map>
constexpr int f() {
  std::map<int, int> m{{1, 20}};
  std::multimap<int, int> t{{1, 22}, {2, 22}};
  m.merge(t);
  return t.size() == 1 ? m.at(1) + m.at(2) : 0;
}
static_assert(f() == 42);
int main() { return f(); }
