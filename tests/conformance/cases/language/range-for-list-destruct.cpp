/* cf-test
purpose = "Destroy backing array elements after leaving a list range."
clauses = ["stmt.ranged", "class.temporary", "dcl.init.list"]
mode = "run"
result = 42
hosted = true
*/
#include <initializer_list>
int live = 0;
struct Item {
  int value;
  Item(int n) : value(n) { ++live; }
  Item(const Item &) = delete;
  ~Item() { --live; }
};
int main() {
  int sum = 0;
  for (const auto &item : {Item(19), Item(23)}) {
    if (live != 2)
      return 1;
    sum += item.value;
  }
  return live == 0 ? sum : 2;
}
