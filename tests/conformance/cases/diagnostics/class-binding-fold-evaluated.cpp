/* cf-test
purpose = "An arithmetic fold over function parameters needs a surrounding unevaluated operand."
clauses = ["dcl.fct.default", "expr.prim.fold"]
mode = "diagnose"
code = "E.param.default"
*/
template<class... T>
int f(T... a, int x = (a + ...)) // cf-fail
{
  return x;
}
int main() { return f<int, int>(1, 41); }
