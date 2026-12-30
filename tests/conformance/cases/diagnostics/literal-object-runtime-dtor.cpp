/* cf-test
purpose = "Diagnose a nonliteral object even when all its member values are known."
clauses = ["dcl.constexpr", "class.dtor"]
mode = "diagnose"
code = "E.constexpr"
*/
struct X {
  int n = 42;
  ~X() {}
};
constexpr X v{}; // cf-fail
int main() { return 42; }
