/* cf-test
purpose = "Reject a read of a mutable member even if its initial value would avoid the failing branch."
clauses = ["expr.const", "dcl.constexpr"]
mode = "diagnose"
code = "E.constexpr"
*/
void outside() {}
struct X {
  mutable int n;
  constexpr ~X() {
    if (n == 1) // cf-fail
      outside();
  }
};
constexpr X x{42};
int main() { return 42; }
