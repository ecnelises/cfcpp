/* cf-test
purpose = "Adding const by reference binding does not freeze the underlying non-const object."
clauses = ["dcl.init.ref","expr.const.cast"]
mode = "run"
result = 42
*/
struct Item {
  int n;
  mutable int m;
};
int main() {
  const Item &it = Item{40, 0};
  const_cast<Item &>(it).n++;
  it.m++;
  return it.n + it.m;
}
