/* cf-test
purpose = "Allow a friend to reverse private inheritance."
clauses = ["expr.static.cast", "class.friend"]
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
  friend const D &read(const B &);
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
  B &b = d.base();
  const D &r = read(b);
  return &r == &d && calls == 0 ? 42 : 1;
}
