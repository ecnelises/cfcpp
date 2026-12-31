/* cf-test
purpose = "Copy an existing constant list through a parenthesized array initializer."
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
constexpr Row rows[1](Row{l});
static_assert(*rows[0].values.begin() == 1);
int main() { return 42; }
