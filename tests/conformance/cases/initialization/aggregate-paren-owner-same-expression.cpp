/* cf-test
purpose = "Allow the backing array to be read before the end of its full-expression."
clauses = ["class.temporary", "expr.const"]
mode = "run"
result = 42
*/
#include <initializer_list>
using List = std::initializer_list<int>;
struct Row {
  List values;
};
constexpr int x = *Row({1, 2}).values.begin();
static_assert(x == 1);
int main() { return 42; }
