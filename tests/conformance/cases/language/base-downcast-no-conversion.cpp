/* cf-test
purpose = "Adjust a base with no competing conversion."
clauses = ["expr.static.cast"]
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
};
int main() {
  D d;
  B &b = d;
  const D &r = static_cast<const D &>(b);
  return &r == &d && calls == 0 ? 42 : 1;
}
