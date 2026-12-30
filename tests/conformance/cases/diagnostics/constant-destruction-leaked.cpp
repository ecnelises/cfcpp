/* cf-test
purpose = "Reject a new-expression whose allocation escapes the hypothetical destructor."
clauses = ["expr.const", "dcl.constexpr"]
mode = "diagnose"
code = "E.constexpr"
*/
struct X {
  int n;
  constexpr ~X() {
    if (n)
      new int(n);
  }
};
constexpr X x{42}; // cf-fail
int main() { return 42; }
