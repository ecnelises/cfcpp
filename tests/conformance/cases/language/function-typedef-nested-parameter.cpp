/* cf-test
purpose = "Apply parameter adjustment inside a second typedef."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
typedef int F(int);
typedef int Higher(F);
int g(int x) { return x + 2; }
int apply(F *f) { return f(40); }
int main() {
  Higher *p = apply;
  return p(g);
}
