/* cf-test
purpose = "Form an arithmetic fold over parameters in an unevaluated operand."
clauses = ["dcl.fct.default", "expr.prim.fold"]
mode = "run"
result = 42
*/
template<class... T> int f(T... a, int x = sizeof((a + ...))) { return x + 38; }
int main() { return f<int, int>(1, 41); }
