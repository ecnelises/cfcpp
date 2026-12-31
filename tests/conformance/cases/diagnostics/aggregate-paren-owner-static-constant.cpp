/* cf-test
purpose = "Reject a constexpr aggregate containing a pointer into an expired list."
clauses = ["dcl.init.list", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
#include <initializer_list>
using List = std::initializer_list<int>;
struct Row {
  List values;
};
constexpr Row row({1, 2}); // cf-fail
static_assert(*row.values.begin() == 1);
int main() { return 42; }
