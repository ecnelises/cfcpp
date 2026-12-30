/* cf-test
purpose = "Check a thread-local constexpr object."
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
thread_local constexpr X x{41};
int main() { return 42; }
