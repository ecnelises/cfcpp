/* cf-test
purpose = "Evaluate an explicit receiver call exactly once for a static member."
clauses = ["class.static.mfct", "expr.ref"]
mode = "run"
result = 42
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
      int v = obj().answer();
      return x == 2 ? v : 0;
    }();
  }
};
int main() { return C{}.f(); }
