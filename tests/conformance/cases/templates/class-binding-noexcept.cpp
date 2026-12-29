/* cf-test
purpose = "The operand of noexcept may use an earlier parameter."
clauses = ["dcl.fct.default", "expr.unary.noexcept"]
mode = "run"
result = 42
*/
template<class T> int f(T a, int x = noexcept(a + 1)) { return x + 41; }
int main() { return f(1); }
