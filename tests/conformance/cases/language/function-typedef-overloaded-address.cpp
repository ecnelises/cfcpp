/* cf-test
purpose = "Use the complete function type to select an overload by address."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
typedef int F(int);
int x(long) { return 0; }
int x(int n) { return n; }
int main() {
  F *p = x;
  return p(42);
}
