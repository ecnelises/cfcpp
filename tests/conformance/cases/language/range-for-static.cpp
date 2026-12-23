/* cf-test
purpose = "Construct a static list with nontrivial elements only on first entry."
clauses = ["dcl.init.list", "stmt.dcl", "basic.stc.static"]
mode = "run"
result = 42
hosted = true
*/
#include <initializer_list>
int live = 0;
struct Item {
  int value;
  Item(int n) : value(n) { ++live; }
  ~Item() { --live; }
};
const Item *get(int n) {
  static auto items = {Item(n), Item(n + 1)};
  return items.begin();
}
int main() {
  if (live)
    return 1;
  auto first = get(20);
  if (live != 2 || get(90) != first)
    return 2;
  return first[1].value + first[1].value;
}
