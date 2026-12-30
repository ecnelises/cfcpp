/* cf-test
purpose = "Allow a member to reverse private inheritance."
clauses = ["expr.static.cast", "class.access.base"]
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
struct D : Pad, private B {
  B &base() { return *this; }
  static const D &read(const B &b) { return static_cast<const D &>(b); }
  int bonus = 2;
  D() = default;
  D(const B &) {
    calls++;
    bonus = 8;
  }
};
int main() {
  D d;
  B &b = d.base();
  const D &r = D::read(b);
  return &r == &d && calls == 0 ? 42 : 1;
}
