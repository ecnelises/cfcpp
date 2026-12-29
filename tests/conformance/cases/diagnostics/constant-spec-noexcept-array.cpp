/* cf-test
purpose = "Reject an implicit array address test in a noexcept-specifier."
clauses = ["except.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
inline int q[2];
void f() noexcept(q); // cf-fail
int main() { return noexcept(f()) ? 42 : 1; }
