/* cf-test
purpose = "Dereference the left operand of arrow before binding the object"
clauses = ["dcl.fct","expr.ref"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  int f(this S &a) { return a.x; }
};
int main() {
  S s{42};
  S *p = &s;
  return p->f();
}
