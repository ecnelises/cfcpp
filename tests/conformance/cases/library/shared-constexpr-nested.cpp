/* cf-test
purpose = "Repeat a row and copy it to a bounded array created for overwrite."
clauses = ["expr.const", "util.smartptr.shared.create"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <memory>
constexpr int f() {
  int row[2] = {20, 22};
  auto p = std::make_shared<int[][2]>(3, row);
  auto q = std::make_shared_for_overwrite<int[2][2]>();
  q[0][0] = p[2][0];
  q[0][1] = p[2][1];
  return q[0][0] + q[0][1];
}
static_assert(f() == 42);
int main() { return f(); }
