/* cf-test
purpose = "Take the address of an unqualified static member in a closure."
clauses = ["expr.prim.lambda.capture", "expr.unary.op"]
mode = "run"
result = 42
*/
struct S {
  static int f() { return 42; }
  auto get() {
    return [this] {
      constexpr auto p = &f;
      return p();
    }();
  }
};
int main() { return S{}.get(); }
