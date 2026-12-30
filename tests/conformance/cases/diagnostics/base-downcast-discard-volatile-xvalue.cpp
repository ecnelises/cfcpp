/* cf-test
purpose = "Reject a downcast from a volatile xvalue when no constructor accepts it."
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
  auto &&r = static_cast<D &&>(static_cast<volatile B &&>(b)); // cf-fail
  return &r == &d && calls == 0 ? 42 : 1;
}
