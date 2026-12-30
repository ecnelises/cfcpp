/* cf-test
purpose = "Select the inherited static overload introduced by a using declaration."
clauses = ["expr.prim.lambda.capture", "namespace.udecl"]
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
      constexpr auto p = answer(42);
      return p;
    }();
  }
};
int main() { return C{}.run(); }
