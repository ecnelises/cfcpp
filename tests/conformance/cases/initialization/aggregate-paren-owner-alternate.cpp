/* cf-test
purpose = "Clean up the alternative list in a conditional initializer."
clauses = ["dcl.init.list", "expr.cond", "class.temporary"]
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
    Row row(false ? List{{3}} : List{Item{1}, Item{2}});
    if (order != 21)
      return 1;
  }
  return order == 21 ? 42 : 2;
}
