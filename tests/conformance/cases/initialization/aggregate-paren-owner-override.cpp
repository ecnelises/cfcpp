/* cf-test
purpose = "Replace a default list initializer with the explicit parenthesized argument."
clauses = ["dcl.init.list", "dcl.init.aggr"]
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
  List a = {{3}};
};
int main() {
  {
    Row row({{1}, {2}});
    if (order != 21)
      return 1;
  }
  return order == 21 ? 42 : 2;
}
