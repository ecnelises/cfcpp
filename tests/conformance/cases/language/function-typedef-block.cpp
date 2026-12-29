/* cf-test
purpose = "Declare a function after a local variable."
clauses = ["dcl.decl"]
mode = "run"
result = 42
*/
int f(int n) { return n; }
int main() {
  int x = 42, f(int);
  return f(x);
}
