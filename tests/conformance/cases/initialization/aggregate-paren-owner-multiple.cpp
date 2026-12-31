/* cf-test
purpose = "Destroy backing arrays of two arguments in reverse order."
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
    Pair both({{1}}, {{2}});
    if (order != 21)
      return 1;
  }
  return order == 21 ? 42 : 2;
}
