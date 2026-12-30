/* cf-test
purpose = "Write through a mutable downcast and read through the original object."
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
  D &r = static_cast<D &>(b);
  r.value = 42;
  return d.value;
}
