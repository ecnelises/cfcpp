/* cf-test
purpose = "Reject a named downcast through an ambiguous base."
clauses = ["expr.static.cast", "class.mi"]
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
struct A : B {};
struct C : B {};
struct D : A, C {
  B &get() { return (A &)*this; }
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
