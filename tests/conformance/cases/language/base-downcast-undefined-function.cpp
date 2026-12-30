/* cf-test
purpose = "Avoid odr-use of an undefined conversion function on the base."
clauses = ["expr.static.cast", "basic.def.odr"]
mode = "run"
result = 42
*/
int calls;
struct Pad {
  int n = 7;
};
struct D;
struct B {
  operator const D &() const;
  int value = 40;
};
struct D : Pad, B {
  int bonus = 2;
  D() = default;
};
int main() {
  D d;
  B &b = d;
  const D &r = static_cast<const D &>(b);
  return &r == &d && calls == 0 ? 42 : 1;
}
