/* cf-test
purpose = "Diagnose ambiguous conversions across inherited static candidates."
clauses = ["expr.prim.lambda.capture", "over.best.ics"]
mode = "diagnose"
code = "E.overload.ambiguous"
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
    return [this] { return answer(1.5); }(); // cf-fail
  }
};
int main() { return C{}.run(); }
