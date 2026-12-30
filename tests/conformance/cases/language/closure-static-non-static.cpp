/* cf-test
purpose = "Select a non-static overload using the captured receiver."
clauses = ["expr.prim.lambda.capture", "over.match.funcs"]
mode = "run"
result = 2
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
    return [this] { return answer(); }();
  }
};
int main() { return C{}.run(); }
