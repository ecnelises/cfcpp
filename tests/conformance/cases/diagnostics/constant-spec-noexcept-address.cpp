/* cf-test
purpose = "An object address is not a valid constant conversion to bool."
clauses = ["except.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
inline int i;
int f() noexcept(&i); // cf-fail
int main() { return 0; }
