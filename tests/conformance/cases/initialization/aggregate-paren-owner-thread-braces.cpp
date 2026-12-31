/* cf-test
purpose = "Retain the backing array of a braced thread-local aggregate."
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
};
int main() {
  {
    thread_local Row row{{{1}, {2}}};
    if (order != 0 || row.values.begin()->n != 1)
      return 1;
  }
  return order == 0 ? 42 : 2;
}
