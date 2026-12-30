/* cf-test
purpose = "Retain the side effect before an explicit derived to base cast."
clauses = ["class.static.mfct", "expr.ref", "expr.static.cast"]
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
      int v = (++x, static_cast<B &>(*this)).answer();
      return v + x;
    }();
  }
};
int main() { return C{}.run(); }
