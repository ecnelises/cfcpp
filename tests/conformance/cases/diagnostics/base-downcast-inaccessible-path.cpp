/* cf-test
purpose = "Reject a private intermediate base in a public base path."
clauses = ["expr.static.cast", "class.access.base"]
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
struct M : Pad, B {};
struct D : private M {
  B &base() { return *this; }
  int bonus = 2;
  D() = default;
  D(const B &) {
    calls++;
    bonus = 8;
  }
};
const D &read(const B &b) { return static_cast<const D &>(b); } // cf-fail
int main() {
  D d;
  B &b = d.base();
  const D &r = read(b);
  return &r == &d && calls == 0 ? 42 : 1;
}
