/* cf-test
purpose = "Similar field offsets cannot make a base of an unrelated object a valid downcast operand."
clauses = ["expr.const", "expr.static.cast"]
mode = "diagnose"
code = "E.constexpr"
*/
struct Base {
  int n = 7;
  virtual constexpr int value() const { return n; }
};
struct Derived : Base {
  int i = 35;
  constexpr int value() const override { return n + i; }
};
constexpr int use(const Base &b) { return b.value(); }
struct Else : Base {
  int v = 23;
};
constexpr int down(const Base &b) {
  return static_cast<const Derived &>(b).i; // cf-fail
}
struct Bad {
  Else object;
  int n = down(object);
};
constexpr Bad bad{};
int main() { return 1; }
