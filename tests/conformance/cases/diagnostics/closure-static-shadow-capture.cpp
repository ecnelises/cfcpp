/* cf-test
purpose = "A same-named capture hides the static overload set."
clauses = ["expr.prim.lambda.capture", "basic.lookup.unqual"]
mode = "diagnose"
code = "E.sema"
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
    return [this] { return [this, answer = 0] { return answer(0); }(); }(); // cf-fail
  }
};
int main() { return C{}.run(); }
