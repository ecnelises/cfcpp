/* cf-test
purpose = "A constructor use before its out-of-class default definition reaches the initialized object."
clauses = ["dcl.fct.def.default", "class.base.init"]
mode = "run"
result = 42
*/
struct Guard { int n = 42; Guard(); };
int read() { Guard g; return g.n; }
Guard::Guard() = default;
int main() { return read(); }
