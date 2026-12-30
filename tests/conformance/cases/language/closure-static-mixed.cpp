/* cf-test
purpose = "Resolve a static zero argument overload in the presence of a non-static overload."
clauses = ["expr.prim.lambda.capture", "over.match.funcs"]
mode = "run"
result = 42
*/
struct C {
  static constexpr int answer() { return 42; }
  int x = 1;
  int answer(int) { return 0; }
  int f() {
    return [this] {
      if constexpr (answer() == 42)
        return x + 41;
      return 0;
    }();
  }
};
int main() { return C{}.f(); }
