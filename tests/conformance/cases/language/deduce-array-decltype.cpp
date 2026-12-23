/* cf-test
purpose = "The element type names an earlier parameter inside a decltype operand."
clauses = ["basic.scope.param","temp.deduct.type"]
mode = "run"
result = 42
*/
template <class T, unsigned N> int f(T v, decltype(v) (&a)[N]) { return N + v; }
int main() {
  int a[2];
  return f(40, a);
}
