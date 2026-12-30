/* cf-test
purpose = "Reject an indirect virtual base in a named cast."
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
struct A : virtual B {};
struct D : A {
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
