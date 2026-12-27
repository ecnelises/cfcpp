/* cf-test
purpose = "A backing array follows the full-expression lifetime exception for a parenthesized aggregate member."
clauses = ["class.temporary", "dcl.init.list", "dcl.init.aggr"]
mode = "run"
result = 42
*/
#include <initializer_list>
int order;
struct Item {
  int n;
  ~Item() { order = order * 10 + n; }
};
struct Row { std::initializer_list<Item> values; };
int main() {
  {
    Row keep{{Item{3}}};
    if (order) return 1;
    Row short_lived({Item{1}, Item{2}});
    if (order != 21 || keep.values.begin()->n != 3) return 2;
  }
  return order == 213 ? 42 : 3;
}
