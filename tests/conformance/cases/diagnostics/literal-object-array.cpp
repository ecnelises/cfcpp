/* cf-test
purpose = "Reject arrays of nonliteral elements."
clauses = ["basic.types"]
mode = "diagnose"
code = "E.constexpr"
*/
struct X {
  int n = 42;
  ~X() {}
};
constexpr X v[2]{}; // cf-fail
int main() { return 42; }
