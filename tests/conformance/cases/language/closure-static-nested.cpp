/* cf-test
purpose = "Resolve static and non-static members through nested closures."
clauses = ["class.static.mfct", "expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
struct C {
  static constexpr int answer() { return 42; }
  int x = 1;
  int f() {
    return [this] {
      return [this] {
        static_assert(answer() == 42);
        return x + 41;
      }();
    }();
  }
};
int main() { return C{}.f(); }
