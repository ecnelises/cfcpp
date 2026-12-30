/* cf-test
purpose = "Use a converting constructor to bind a const lvalue reference from an xvalue."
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
  auto &&r = static_cast<const D &>(static_cast<B &&>(b));
  return &r != &d && calls == 1 ? 42 : 1;
}
