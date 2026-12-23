/* cf-test
purpose = "Insert and update mapped values in a constant expression."
clauses = ["map.access","map.modifiers"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <map>
constexpr int f() {
  std::map<int, int> m;
  m[1] = 20;
  m.emplace(2, 1);
  m.insert_or_assign(2, 22);
  return m.at(1) + m.at(2);
}
static_assert(f() == 42);
int main() { return f(); }
