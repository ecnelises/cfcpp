/* cf-test
purpose = "Reject a virtual base even when a constructor could create a temporary."
clauses = ["expr.static.cast", "class.mi"]
mode = "diagnose"
code = "E.cast.virtual-base"
*/
int calls;
struct Pad {
  int n = 7;
};
struct B {
  int value = 40;
};
struct D : Pad, virtual B {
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
  const D &r = static_cast<const D &>(b); // cf-fail
  return &r == &d && calls == 0 ? 42 : 1;
}
