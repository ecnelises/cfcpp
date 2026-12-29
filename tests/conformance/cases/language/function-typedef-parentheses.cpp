/* cf-test
purpose = "Parenthesize the typedef name inside a function declarator."
clauses = ["dcl.typedef"]
mode = "run"
result = 42
*/
typedef int(F)(int);
int g(int n) { return n; }
int main() {
  F *p = g;
  return p(42);
}
