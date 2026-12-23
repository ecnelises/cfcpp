/* cf-test
purpose = "Filter out implicit object candidates for an ordinary function pointer"
clauses = ["dcl.fct","over.over"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int f(this S &a) { return 42; }
  int f() && { return 0; }
};
int main() {
  int (*p)(S &) = &S::f;
  S a;
  return p(a);
}
