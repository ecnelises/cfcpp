/* cf-test
purpose = "Reject a non-constant receiver in a static call used as an if constexpr condition."
clauses = ["class.static.mfct", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct C {
  static constexpr int answer() { return 42; }
  int x = 1;
  C &obj() {
    ++x;
    return *this;
  }
  int f() {
    return [this] {
      if constexpr (obj().answer() == 42) // cf-fail
        return 42;
      return 0;
    }();
  }
};
int main() { return C{}.f(); }
