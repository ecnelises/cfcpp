/* cf-test
purpose = "Keep both arrays alive through a braced aggregate declaration."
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
struct Pair {
  List a;
  List b;
};
int main() {
  {
    Pair both{{{1}}, {{2}}};
    if (order != 0)
      return 1;
  }
  return order == 21 ? 42 : 2;
}
