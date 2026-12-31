/* cf-test
purpose = "Preserve a constant list with a separate static owner."
clauses = ["class.temporary", "expr.const"]
mode = "run"
result = 42
*/
#include <initializer_list>
using List = std::initializer_list<int>;
struct Row {
  List values;
};
constexpr List l{1, 2};
constexpr Row row(l);
static_assert(*row.values.begin() == 1);
int main() { return 42; }
