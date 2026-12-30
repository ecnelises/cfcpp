/* cf-test
purpose = "Diagnose volatile elements of an array member."
clauses = ["basic.types"]
mode = "diagnose"
code = "E.constexpr"
*/
struct X {
  volatile int n[2] = {42, 42};
};
constexpr X v{}; // cf-fail
int main() { return 42; }
