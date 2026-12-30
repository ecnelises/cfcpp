/* cf-test
purpose = "Diagnose a nested array of nonliteral elements."
clauses = ["basic.types"]
mode = "diagnose"
code = "E.constexpr"
*/
struct X {
  int n = 42;
  ~X() {}
};
struct Y {
  X x[2];
};
constexpr Y v{}; // cf-fail
int main() { return 42; }
