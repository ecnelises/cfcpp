/* cf-test
purpose = "Reject a runtime pointer producer during constant evaluation of a static call."
clauses = ["class.static.mfct", "expr.ref", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct B {
  static constexpr int answer() { return 40; }
};
struct C : B {
  int x = 1;
  C *obj() {
    ++x;
    return this;
  }
  int run() {
    return [this] {
      constexpr int v = obj()->answer(); // cf-fail
      return v + 2;
    }();
  }
};
int main() { return C{}.run(); }
