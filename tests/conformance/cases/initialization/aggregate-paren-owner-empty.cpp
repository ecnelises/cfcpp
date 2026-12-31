/* cf-test
purpose = "Accept an empty list with no backing elements."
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
    Row row({});
    if (order != 0 || row.values.size() != 0)
      return 1;
  }
  return order == 0 ? 42 : 2;
}
