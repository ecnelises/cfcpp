/* cf-test
purpose = "Run element destructors before the enclosing aggregate leaves its block."
clauses = ["dcl.init.list", "class.temporary"]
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
  ~Row() { order = order * 10 + 3; }
};
int main() {
  {
    Row row({{1}, {2}});
    if (order != 21)
      return 1;
  }
  return order == 213 ? 42 : 2;
}
