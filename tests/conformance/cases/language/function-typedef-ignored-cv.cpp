/* cf-test
purpose = "Ignore top-level const added via a function typedef."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
typedef int F(int);
const F plus;
int plus(int n) { return n; }
int main() { return plus(42); }
