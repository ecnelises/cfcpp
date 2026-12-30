/* cf-test
purpose = "Bypass a deleted conversion function on the base."
clauses = ["expr.static.cast", "class.conv.fct"]
mode = "run"
result = 42
*/
int calls;
struct Pad {
  int n = 7;
};
struct D;
struct B {
  operator const D &() const = delete;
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
  const D &r = static_cast<const D &>(b);
  return &r == &d && calls == 0 ? 42 : 1;
}
