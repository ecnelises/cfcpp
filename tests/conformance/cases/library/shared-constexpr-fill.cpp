/* cf-test
purpose = "Fill every element of a dynamically sized shared array."
clauses = ["expr.const", "util.smartptr.shared.create", "util.smartptr.shared.obs"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <memory>
constexpr int f() {
  auto p = std::make_shared<int[]>(3, 14);
  return p[0] + p[1] + p[2];
}
static_assert(f() == 42);
int main() { return f(); }
