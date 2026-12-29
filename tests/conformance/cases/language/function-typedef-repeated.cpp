/* cf-test
purpose = "Redeclare a typedef with a different parameter name."
clauses = ["dcl.typedef"]
mode = "run"
result = 42
*/
typedef int F(int);
typedef int F(int n);
int f(int n) { return n; }
int main() {
  F *p = f;
  return p(42);
}
