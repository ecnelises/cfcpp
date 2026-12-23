/* cf-test
purpose = "Retain iterators through map emplacement in a constant expression."
clauses = ["map.modifiers"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <map>
constexpr int f() {
  std::map<int, int> m;
  auto r = m.try_emplace(1, 20);
  auto q = m.try_emplace(2, 22);
  return r.first->second + q.first->second;
}
static_assert(f() == 42);
int main() { return f(); }
