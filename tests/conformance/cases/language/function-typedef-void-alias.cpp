/* cf-test
purpose = "Use a void alias as the sole parameter of a function typedef."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
using V = void;
typedef int F(V);
int get() { return 42; }
int main() {
  F *p = get;
  return p();
}
