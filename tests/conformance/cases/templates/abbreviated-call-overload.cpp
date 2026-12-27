/* cf-test
purpose = "Partial ordering distinguishes an abbreviated pointer parameter from a value parameter."
clauses = ["dcl.fct", "temp.func.order"]
mode = "run"
result = 42
*/
int pick(auto) { return 0; }
int pick(auto *x) { return *x; }
int main() {
  int i = 42;
  return pick(&i);
}
