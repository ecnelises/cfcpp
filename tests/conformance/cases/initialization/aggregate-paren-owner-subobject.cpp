/* cf-test
purpose = "End the lifetime of a temporary bound inside the argument aggregate."
clauses = ["class.temporary", "dcl.init.ref"]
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
    Box obj(Link{Item{1}});
    if (order != 1)
      return 1;
  }
  return order == 1 ? 42 : 2;
}
