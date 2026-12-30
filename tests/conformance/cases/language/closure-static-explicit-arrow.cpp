/* cf-test
purpose = "Preserve side effects when the receiver returns a pointer."
clauses = ["class.static.mfct", "expr.ref"]
mode = "run"
result = 42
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
      int v = obj()->answer();
      return v + x;
    }();
  }
};
int main() { return C{}.run(); }
