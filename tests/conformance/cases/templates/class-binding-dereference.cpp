/* cf-test
purpose = "Inspect a dereferenced parameter in an unevaluated operand."
clauses = ["dcl.fct.default", "expr.sizeof"]
mode = "run"
result = 42
*/
template<class T> int f(T *a, int x = sizeof(*a)) { return x + 38; }
int main() {
  int a = 4;
  return f(&a);
}
