/* cf-test
purpose = "Reject a destructor path that calls a runtime function."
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
constexpr X x{41};
int main() { return 42; }
