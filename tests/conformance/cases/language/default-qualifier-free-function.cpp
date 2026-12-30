/* cf-test
purpose = "Distinguish a qualifier from an earlier function parameter."
clauses = ["dcl.fct.default", "basic.scope.param"]
mode = "run"
result = 42
*/
enum E { v = 42 };
int f(int E = 1, int i = E::v) { return i; }
int main() { return f(); }
