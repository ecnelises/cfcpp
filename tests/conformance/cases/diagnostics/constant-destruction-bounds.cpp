/* cf-test
purpose = "Reject a store beyond the last element during destruction."
clauses = ["dcl.constexpr", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct X {
  int a[3];
  int n;
  constexpr ~X() {
    if (n == 3)
      a[n] = 42; // cf-fail
  }
};
constexpr X x{{}, 3};
int main() { return 42; }
