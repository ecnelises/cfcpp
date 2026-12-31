/* cf-test
purpose = "Use the list until the enclosing function call completes."
clauses = ["dcl.init.list", "expr.call"]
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
void use(List items) {
  if (order || items.size() != 2)
    order = 9;
}
int main() {
  {
    use(Row({{1}, {2}}).values);
    if (order != 21)
      return 1;
  }
  return order == 21 ? 42 : 2;
}
