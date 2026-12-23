/* cf-test
purpose = "Use a qualified address as an ordinary function pointer"
clauses = ["dcl.fct","expr.unary.op"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  int get(this S &s) { return s.x; }
};
int main() {
  int (*p)(S &) = &S::get;
  S s{42};
  return p(s);
}
