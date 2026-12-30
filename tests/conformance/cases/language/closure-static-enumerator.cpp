/* cf-test
purpose = "Evaluate an unqualified static call in an enumerator initializer."
clauses = ["class.static.mfct", "dcl.enum"]
mode = "run"
result = 42
*/
struct C {
  static constexpr int answer() { return 42; }
  int x = 1;
  int f() {
    return [this] {
      enum { e = answer() };
      return e;
    }();
  }
};
int main() { return C{}.f(); }
