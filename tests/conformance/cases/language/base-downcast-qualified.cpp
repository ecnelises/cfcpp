/* cf-test
purpose = "Recover a const derived object from a const base lvalue."
clauses = ["expr.static.cast", "conv.qual"]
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
  auto &&r = static_cast<const D &>(static_cast<const B &>(b));
  return &r == &d && calls == 0 ? 42 : 1;
}
