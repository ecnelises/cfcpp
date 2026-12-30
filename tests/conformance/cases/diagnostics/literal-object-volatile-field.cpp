/* cf-test
purpose = "Diagnose a volatile non-variant data member."
clauses = ["basic.types"]
mode = "diagnose"
code = "E.constexpr"
*/
struct X {
  volatile int n = 42;
};
constexpr X v{}; // cf-fail
int main() { return 42; }
