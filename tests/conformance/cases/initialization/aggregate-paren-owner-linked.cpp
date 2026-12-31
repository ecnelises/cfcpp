/* cf-test
purpose = "Keep nested reference members alive through an enclosing braced reference binding."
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
    const Box &obj = Box{{Item{1}}};
    if (order != 0)
      return 1;
  }
  return order == 1 ? 42 : 2;
}
