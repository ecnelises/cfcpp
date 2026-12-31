/* cf-test
purpose = "Reject a constant read through the list after the initializing statement."
clauses = ["dcl.init.list", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
#include <initializer_list>
using List = std::initializer_list<int>;
struct Row {
  List values;
};

constexpr int f() {
  Row row({1, 2});
  return *row.values.begin(); // cf-fail
}
static_assert(f() == 1);
int main() { return 42; }
