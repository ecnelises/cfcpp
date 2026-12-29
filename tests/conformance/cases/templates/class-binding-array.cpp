/* cf-test
purpose = "A reference parameter retains its deduced array extent inside sizeof."
clauses = ["dcl.fct.default", "expr.sizeof"]
mode = "run"
result = 42
*/
template<class T, int N> int f(T (&a)[N], int x = sizeof(a)) { return x + 34; }
int main() {
  int a[2];
  return f(a);
}
