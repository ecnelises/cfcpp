/* cf-test
purpose = "The address of an explicit object member includes all ordinary parameters even if their types are repeated."
clauses = ["dcl.fct", "expr.unary.op", "over.over"]
mode = "run"
result = 42
years = [23, 26]
*/
struct S {
  int n;
  int add(this const S &a, const S &b, const S &c) {
    return a.n + b.n + c.n;
  }
};
int main() {
  int (*p)(const S &, const S &, const S &) = &S::add;
  return p({12}, {10}, {20});
}
