/* cf-test
purpose = "Evaluate the inherited static candidate in a generic nested closure."
clauses = ["expr.prim.lambda.capture", "expr.prim.lambda.closure"]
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
      return [this](auto n) {
        if constexpr (answer(42) == 42)
          return n;
        return 0;
      }(42);
    }();
  }
};
int main() { return C{}.run(); }
