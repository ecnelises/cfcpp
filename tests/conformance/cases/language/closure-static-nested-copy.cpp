/* cf-test
purpose = "Read the captured copy only for the non-static operand of a selected return."
clauses = ["expr.prim.lambda.capture", "stmt.if"]
mode = "run"
result = 42
*/
struct B {
  static constexpr int answer(int i) { return i; }
  static int answer(float) = delete;
};
struct C : B {
  using B::answer;
  int x = 2;
  int answer() const { return x; }
  int run() {
    return [this] {
      return [*this] {
        if constexpr (answer(42) == 42)
          return x + 40;
        return 0;
      }();
    }();
  }
};
int main() { return C{}.run(); }
