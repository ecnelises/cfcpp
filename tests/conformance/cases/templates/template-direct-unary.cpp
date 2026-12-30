/* cf-test
purpose = "A unary operation on a literal is not a parameter declaration."
clauses = ["dcl.ambig.res", "expr.unary.op"]
mode = "run"
result = 42
*/
template<class T> constexpr T v(-42);
int main() { return -v<int>; }
