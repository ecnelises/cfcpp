/* cf-test
purpose = "Reject a read of a mutable global variable."
clauses = ["expr.const", "dcl.constexpr"]
mode = "diagnose"
code = "E.constexpr"
*/
int counter = 1;
struct X {
  int n;
  constexpr ~X() {
    if (n == 42)
      n = counter; // cf-fail
  }
};
constexpr X x{42};
int main() { return 42; }
