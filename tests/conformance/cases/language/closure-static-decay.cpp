/* cf-test
purpose = "Decay a static member name to a function pointer in a constant initializer."
clauses = ["expr.prim.lambda.capture", "conv.func"]
mode = "run"
result = 42
*/
struct C {
  static constexpr int answer() { return 42; }
  int x = 1;
  int f() {
    return [this] {
      constexpr auto p = answer;
      return p();
    }();
  }
};
int main() { return C{}.f(); }
