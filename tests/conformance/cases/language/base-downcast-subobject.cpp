/* cf-test
purpose = "Recover a derived subobject inside a further derived object."
clauses = ["expr.static.cast", "class.derived"]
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
struct M : Pad, B {};
struct D : M {
  int bonus = 2;
  D() = default;
  D(const B &) {
    calls++;
    bonus = 8;
  }
};
const D &read(const B &b) { return static_cast<const D &>(b); }
struct E : D {
  int code;
};
int main() {
  E d;
  B &b = d;
  const D &r = read(b);
  return &r == &d && calls == 0 ? 42 : 1;
}
