/* cf-test
purpose = "Release a list argument inside a nested aggregate."
clauses = ["class.temporary", "dcl.init.list"]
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
struct Table {
  Row first;
};
int main() {
  {
    Table table(Row{{{1}, {2}}});
    if (order != 21)
      return 1;
  }
  return order == 21 ? 42 : 2;
}
