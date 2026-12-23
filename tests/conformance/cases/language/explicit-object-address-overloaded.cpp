/* cf-test
purpose = "Select the explicit object overload matching an ordinary function pointer"
clauses = ["dcl.fct","over.over"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int f(this S &a) { return 42; }
  int f(this S &&a) { return 0; }
};
int main() {
  int (*p)(S &) = &S::f;
  S a;
  return p(a);
}
