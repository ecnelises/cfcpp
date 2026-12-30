/* cf-test
purpose = "Return the adjusted reference across a function boundary."
clauses = ["expr.static.cast", "stmt.return"]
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
const D &read(const B &b) { return static_cast<const D &>(b); }
int main() {
  D d;
  B &b = d;
  const D &r = read(b);
  return &r == &d && calls == 0 ? 42 : 1;
}
