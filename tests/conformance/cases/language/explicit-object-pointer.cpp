/* cf-test
purpose = "A function pointer to an explicit object function can use an unrelated first parameter type."
clauses = ["dcl.fct", "expr.unary.op"]
mode = "run"
result = 42
years = [23, 26]
*/
struct S {
  int read(this const int *p) { return *p; }
};
int main() {
  auto p = &S::read;
  int n = 42;
  return p(&n);
}
