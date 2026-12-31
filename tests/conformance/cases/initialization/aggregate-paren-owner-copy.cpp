/* cf-test
purpose = "Preserve the lifetime of a previously initialized list copied into an aggregate."
clauses = ["dcl.init.list"]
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
    List original{{1}, {2}};
    Row row(original);
    if (order != 0 || row.values.begin()->n != 1)
      return 1;
  }
  return order == 21 ? 42 : 2;
}
