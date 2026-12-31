/* cf-test
purpose = "Reject the expired backing array of an explicitly typed argument in a constexpr declaration."
clauses = ["dcl.init.list", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
#include <initializer_list>
using List = std::initializer_list<int>;
struct Row {
  List values;
};
constexpr Row row(List{1, 2}); // cf-fail
static_assert(*row.values.begin() == 1);
int main() { return 42; }
