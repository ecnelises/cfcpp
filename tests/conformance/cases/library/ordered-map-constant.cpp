/* cf-test
purpose = "Index, assign and emplace a map at compile time."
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
  m.insert_or_assign(1, 22);
  m.try_emplace(2, 20);
  return m.at(1) + m[2];
}
static_assert(f() == 42);
int main() { return f(); }
