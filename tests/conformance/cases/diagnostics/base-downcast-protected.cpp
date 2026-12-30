/* cf-test
purpose = "Reject a named downcast through a protected base outside its access context."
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
struct D : protected B {
  B &get() { return *this; }
  int bonus = 2;
  D() = default;
  D(const B &) {
    calls++;
    bonus = 8;
  }
};
int main() {
  D d;
  B &b = d.get();
  const D &r = static_cast<const D &>(b); // cf-fail
  return &r == &d && calls == 0 ? 42 : 1;
}
