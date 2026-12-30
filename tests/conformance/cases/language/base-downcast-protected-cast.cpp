/* cf-test
purpose = "Reverse protected inheritance using cast notation."
clauses = ["expr.static.cast", "expr.cast", "class.access.base"]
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
struct D : protected B {
  B &get() { return *this; }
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
  const D &r = (const D &)(b);
  return &r == &d && calls == 0 ? 42 : 1;
}
