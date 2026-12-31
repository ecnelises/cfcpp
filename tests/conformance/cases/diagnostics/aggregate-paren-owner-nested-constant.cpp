/* cf-test
purpose = "Reject escaped temporary storage in a nested constant aggregate."
clauses = ["class.temporary", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
#include <initializer_list>
using List = std::initializer_list<int>;
struct Row {
  List values;
};
struct Table {
  Row r;
};
constexpr Table table(Row{{1, 2}}); // cf-fail
constexpr auto row = table.r;
static_assert(*row.values.begin() == 1);
int main() { return 42; }
