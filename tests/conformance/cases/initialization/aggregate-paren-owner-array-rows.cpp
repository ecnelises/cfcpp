/* cf-test
purpose = "End the lifetimes of nested backing arrays passed to a parenthesized array initializer."
clauses = ["class.temporary", "dcl.init"]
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
    Row rows[2](Row{{{1}}}, Row{{{2}}});
    if (order != 21)
      return 1;
  }
  return order == 21 ? 42 : 2;
}
