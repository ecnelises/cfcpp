/* cf-test
purpose = "Reject a failing destructor after implicit zero initialization."
clauses = ["dcl.constexpr", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
void outside() {}
struct X {
  int n;
  constexpr ~X() {
    if (n != 42)
      outside(); // cf-fail
  }
};
constexpr X x{};
int main() { return 42; }
