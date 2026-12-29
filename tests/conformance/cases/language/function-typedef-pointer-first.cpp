/* cf-test
purpose = "Declare a pointer and a function using the same type name."
clauses = ["dcl.decl"]
mode = "run"
result = 42
*/
typedef int F(int);
F *p, f;
int f(int n) { return n; }
int main() {
  p = f;
  return p(42);
}
