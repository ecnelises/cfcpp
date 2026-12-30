/* cf-test
purpose = "Do not treat a selected non-static member call as a static constant expression."
clauses = ["expr.prim.lambda.capture", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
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
      static_assert(answer() == 2); // cf-fail
      return 42;
    }();
  }
};
int main() { return C{}.run(); }
