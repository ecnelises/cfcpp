/* cf-test
purpose = "Use the constructor when casting to a derived value."
clauses = ["expr.static.cast", "class.conv.ctor"]
mode = "run"
result = 42
*/
int calls;
struct Pad {
  int n = 7;
};
struct B {
  int value = 40;
};
struct D : Pad, B {
  int bonus = 2;
  D() = default;
  D(const B &) {
    calls++;
    bonus = 8;
  }
};
int main() {
  D d;
  B &b = d;
  D r = static_cast<D>(b);
  return &r != &d && calls == 1 ? 42 : 1;
}
