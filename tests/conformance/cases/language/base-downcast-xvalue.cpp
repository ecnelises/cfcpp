/* cf-test
purpose = "Adjust a base xvalue to a derived xvalue."
clauses = ["expr.static.cast", "basic.lval"]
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
  auto &&r = static_cast<D &&>(static_cast<B &&>(b));
  return &r == &d && calls == 0 ? 42 : 1;
}
