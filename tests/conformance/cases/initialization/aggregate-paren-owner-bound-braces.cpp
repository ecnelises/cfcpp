/* cf-test
purpose = "Keep a braced aggregate and its elements alive through a reference binding."
clauses = ["dcl.init.list", "dcl.init.ref"]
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
    Row const &row = Row{{{1}, {2}}};
    if (order != 0 || row.values.begin()->n != 1)
      return 1;
  }
  return order == 21 ? 42 : 2;
}
