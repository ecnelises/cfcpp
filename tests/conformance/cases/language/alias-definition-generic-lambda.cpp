/* cf-test
purpose = "Preserve a generic lambda parameter in an unevaluated operand."
clauses = ["dcl.typedef", "expr.prim.lambda"]
mode = "run"
result = 42
*/
using X = decltype([](auto x) { return x; });
int main() { return X{}(42); }
