/* cf-test
purpose = "Respect the full-expression boundary for a const list member."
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
  const List a;
};
int main() {
  {
    Row row({{1}, {2}});
    if (order != 21)
      return 1;
  }
  return order == 21 ? 42 : 2;
}
