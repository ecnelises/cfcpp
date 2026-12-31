/* cf-test
purpose = "Clean up the selected nested reference initializer exactly once."
clauses = ["class.temporary", "expr.cond"]
mode = "run"
result = 42
*/
int order;
struct Item {
  int n;
  ~Item() { order = order * 10 + n; }
};
struct Link {
  Item const &v;
};
struct Box {
  Link first;
};
int main() {
  {
    Box obj(true ? Link{Item{1}} : Link{Item{2}});
    if (order != 1)
      return 1;
  }
  return order == 1 ? 42 : 2;
}
