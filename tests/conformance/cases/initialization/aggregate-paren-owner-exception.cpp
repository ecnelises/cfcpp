/* cf-test
purpose = "Avoid destroying a released backing array again during stack unwinding."
clauses = ["dcl.init.list", "except.ctor"]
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
    try {
      Row row({{1}, {2}});
      if (order != 21)
        return 3;
      throw 1;
    } catch (int) {
    }
    if (order != 21)
      return 1;
  }
  return order == 21 ? 42 : 2;
}
