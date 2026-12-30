/* cf-test
purpose = "Reject a runtime field passed to a static function in a constant expression."
clauses = ["class.static.mfct", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct C {
  static constexpr int g(int i) { return i; }
  int x = 42;
  int f() {
    return [this] {
      if constexpr (g(x) == 42) // cf-fail
        return 42;
      return 0;
    }();
  }
};
int main() { return C{}.f(); }
