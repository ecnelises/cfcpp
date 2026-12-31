/* cf-test
purpose = "Retain the storage of a braced constexpr array of aggregates."
clauses = ["class.temporary", "expr.const"]
mode = "run"
result = 42
*/
#include <initializer_list>
using List = std::initializer_list<int>;
struct Row {
  List values;
};
constexpr Row rows[1]{{{1, 2}}};
static_assert(*rows[0].values.begin() == 1);
int main() { return 42; }
