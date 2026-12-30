/* cf-test
purpose = "Diagnose destructor access separately from literal type."
clauses = ["dcl.constexpr"]
mode = "diagnose"
code = "E.member.access"
*/
struct X {
  int n = 42;

private:
  constexpr ~X() {}
};
constexpr X v{}; // cf-fail
int main() { return 42; }
