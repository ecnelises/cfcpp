/* cf-test
purpose = "Composite pointer formation protects nested qualification differences with const"
clauses = ["expr.type","conv.qual","expr.cond"]
mode = "run"
result = 42
*/
int main() {
  int i = 42;
  int *x = &i;
  const int *y = &i;
  auto t = true ? &x : &y;
  const int *const *p = t;
  return **p;
}
