/* cf-test
purpose = "Reject incompatible exception specifications across a redeclaration."
clauses = ["except.spec"]
mode = "diagnose"
code = "E.except.spec"
*/
typedef int F(int) noexcept;
F f;
int f(int n) { return n; } // cf-fail
int main() { return f(42); }
