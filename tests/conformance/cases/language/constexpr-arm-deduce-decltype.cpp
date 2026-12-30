/* cf-test
purpose = "Preserve value return deduction despite a discarded lvalue operand."
clauses = ["dcl.spec.auto", "dcl.type.decltype"]
mode = "run"
result = 42
*/
decltype(auto) f() {
  if constexpr (false) {
    static int x;
    return (x);
  }
  return 42;
}
int main() { return f(); }
