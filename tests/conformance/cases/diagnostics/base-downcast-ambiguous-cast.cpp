/* cf-test
purpose = "Reject ambiguous base paths even in cast notation."
clauses = ["expr.static.cast", "expr.cast", "class.mi"]
mode = "diagnose"
code = "E.class.conversion"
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
  const D &r = (const D &)(b); // cf-fail
  return &r == &d && calls == 0 ? 42 : 1;
}
