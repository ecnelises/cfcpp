/* cf-test
purpose = "Release temporaries referenced by two parenthesized array arguments."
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
    Link items[2](Link{Item{1}}, Link{Item{2}});
    if (order != 21)
      return 1;
  }
  return order == 21 ? 42 : 2;
}
