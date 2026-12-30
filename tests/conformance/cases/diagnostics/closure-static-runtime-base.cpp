/* cf-test
purpose = "Check evaluation of an explicit base object when calling a static member."
clauses = ["class.static.mfct", "expr.ref", "expr.const"]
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
      constexpr int v = (++x, static_cast<B &>(*this)).answer(); // cf-fail
      return v + 2;
    }();
  }
};
int main() { return C{}.run(); }
