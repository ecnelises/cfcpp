/* cf-test
purpose = "Destroy the array supplied to a list base subobject."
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
struct Row : List {};
int main() {
  {
    Row row(List{{1}, {2}});
    if (order != 21)
      return 1;
  }
  return order == 21 ? 42 : 2;
}
