/* cf-test
purpose = "Swap detached mapped nodes in a constant expression."
clauses = ["container.node.modifiers"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <map>
constexpr int f() {
  std::map<int, int> m{{1, 20}, {2, 22}};
  auto a = m.extract(2);
  auto b = m.extract(1);
  a.swap(b);
  return b.mapped() + a.mapped();
}
static_assert(f() == 42);
int main() { return f(); }
