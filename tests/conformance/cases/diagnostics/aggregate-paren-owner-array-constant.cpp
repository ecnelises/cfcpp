/* cf-test
purpose = "Reject escaped storage in a parenthesized constant array initializer."
clauses = ["class.temporary", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
#include <initializer_list>
using List = std::initializer_list<int>;
struct Row {
  List values;
};
constexpr Row rows[1](Row{{1, 2}}); // cf-fail
static_assert(*rows[0].values.begin() == 1);
int main() { return 42; }
