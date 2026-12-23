/* cf-test
purpose = "Modify the mapped subobject in a constant expression."
clauses = ["container.node.observers"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <map>
#include <utility>
constexpr int f() {
  std::map<int, int> x{{1, 20}};
  auto h = x.extract(1);
  h.mapped() += 22;
  auto r = x.insert(std::move(h));
  return r.position->second;
}
static_assert(f() == 42);
int main() { return f(); }
