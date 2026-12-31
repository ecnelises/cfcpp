/* cf-test
purpose = "Release the temporary list and its backing array through a reference member."
clauses = ["dcl.init.list", "dcl.init.ref"]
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
struct View {
  List const &items;
};
int main() {
  {
    View view({{1}, {2}});
    if (order != 21)
      return 1;
  }
  return order == 21 ? 42 : 2;
}
