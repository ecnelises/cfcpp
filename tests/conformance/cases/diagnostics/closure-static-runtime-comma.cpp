/* cf-test
purpose = "Check a side effect sequenced before a static call in a constant expression."
clauses = ["class.static.mfct", "expr.comma", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct B {
  static constexpr int answer() { return 40; }
};
struct C : B {
  int x = 1;
  int run() {
    return [this] {
      constexpr int v = (++x, *this).answer(); // cf-fail
      return v + 2;
    }();
  }
};
int main() { return C{}.run(); }
