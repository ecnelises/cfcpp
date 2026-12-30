/* cf-test
purpose = "Bind a const reference to the original object despite a viable converting constructor."
clauses = ["expr.static.cast", "dcl.init.ref"]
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
  auto &&r = static_cast<const D &>(b);
  return &r == &d && calls == 0 ? 42 : 1;
}
