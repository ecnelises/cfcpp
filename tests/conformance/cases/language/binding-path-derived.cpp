/* cf-test
purpose = "Bind a base subobject after choosing between two derived types."
clauses = ["class.temporary", "dcl.init.ref"]
mode = "run"
result = 42
*/
int live;
struct Base {
  int v;
};
struct One : Base {
  One() : Base{42} { ++live; }
  ~One() { --live; }
};
struct Two : Base {
  Two() : Base{17} { ++live; }
  ~Two() { --live; }
};
bool select() { return true; }
int main() {
  static const Base &b =
      select() ? static_cast<Base &&>(One{}) : static_cast<Base &&>(Two{});
  if (live != 1)
    return 2;
  return b.v;
}
