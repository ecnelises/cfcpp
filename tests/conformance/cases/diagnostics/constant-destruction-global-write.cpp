/* cf-test
purpose = "Reject mutation of storage outside the evaluation."
clauses = ["expr.const", "dcl.constexpr"]
mode = "diagnose"
code = "E.constexpr"
*/
int counter;
struct X {
  int n;
  constexpr ~X() {
    if (n == 42)
      ++counter; // cf-fail
  }
};
constexpr X x{42};
int main() { return 42; }
