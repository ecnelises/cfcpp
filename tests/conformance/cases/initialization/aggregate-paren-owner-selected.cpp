/* cf-test
purpose = "Release only the selected list argument in a conditional expression."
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
    Row row(true ? List{Item{1}, Item{2}} : List{{3}});
    if (order != 21)
      return 1;
  }
  return order == 21 ? 42 : 2;
}
