/* cf-test
purpose = "Evaluate a void left operand before releasing a temporary backing array."
clauses = ["expr.type.conv", "expr.comma", "dcl.init.list"]
mode = "run"
result = 42
*/
#include <initializer_list>
int order;
struct Item {
  int n;
  ~Item() { order = order * 10 + n; }
};
using List = std::initializer_list<Item>;
struct Row {
  List values;
};
int main() {
  {
    Row row((void(), List{Item{1}, Item{2}}));
    if (order != 21)
      return 1;
  }
  return order == 21 ? 42 : 2;
}
