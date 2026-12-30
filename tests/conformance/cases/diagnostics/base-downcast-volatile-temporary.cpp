/* cf-test
purpose = "Reject binding a volatile lvalue reference to a temporary."
clauses = ["expr.static.cast", "dcl.init.ref"]
mode = "diagnose"
code = "E.cast.static"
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
  auto &&r = static_cast<const volatile D &>(static_cast<B &&>(b)); // cf-fail
  return &r == &d && calls == 0 ? 42 : 1;
}
