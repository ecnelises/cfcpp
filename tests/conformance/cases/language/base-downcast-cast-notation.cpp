/* cf-test
purpose = "Recover the original object using cast notation."
clauses = ["expr.static.cast", "expr.cast"]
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
  const D &r = (const D &)(b);
  return &r == &d && calls == 0 ? 42 : 1;
}
