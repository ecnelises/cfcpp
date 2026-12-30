/* cf-test
purpose = "Evaluate the left operand of a comma in the object expression."
clauses = ["class.static.mfct", "expr.comma", "expr.ref"]
mode = "run"
result = 42
*/
struct B {
  static constexpr int answer() { return 40; }
};
struct C : B {
  int x = 1;
  int run() {
    return [this] {
      int v = (++x, *this).answer();
      return v + x;
    }();
  }
};
int main() { return C{}.run(); }
