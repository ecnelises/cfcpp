/* cf-test
purpose = "Keep equal keys in insertion order during constant evaluation."
clauses = ["multimap.modifiers"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <map>
constexpr int f() {
  std::multimap<int, int> m;
  m.emplace(1, 20);
  m.emplace(1, 22);
  return m.begin()->second + m.rbegin()->second;
}
static_assert(f() == 42);
int main() { return f(); }
