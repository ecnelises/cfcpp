/* cf-test
purpose = "Reject a call to a non-constexpr constructor."
clauses = ["basic.types"]
mode = "diagnose"
code = "E.constexpr"
*/
struct X {
  int n;
  X() : n(42) {}
};
constexpr X v{}; // cf-fail
int main() { return 42; }
