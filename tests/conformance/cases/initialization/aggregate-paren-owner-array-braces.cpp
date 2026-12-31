/* cf-test
purpose = "Retain nested backing arrays when the array is initialized from braces."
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
int main() {
  {
    Row rows[1]{{{{1}, {2}}}};
    if (order != 0)
      return 1;
  }
  return order == 21 ? 42 : 2;
}
