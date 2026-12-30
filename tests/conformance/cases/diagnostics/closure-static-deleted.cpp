/* cf-test
purpose = "Reject a deleted static candidate selected through a using declaration."
clauses = ["expr.prim.lambda.capture", "dcl.fct.def.delete"]
mode = "diagnose"
code = "E.overload.deleted"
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
    return [this] { return answer(1.0f); }(); // cf-fail
  }
};
int main() { return C{}.run(); }
