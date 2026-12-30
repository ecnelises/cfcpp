/* cf-test
purpose = "Select a static overload by its target function pointer type."
clauses = ["expr.prim.lambda.capture", "over.over"]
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
      constexpr int (*p)(int) = answer;
      return p(42);
    }();
  }
};
int main() { return C{}.run(); }
