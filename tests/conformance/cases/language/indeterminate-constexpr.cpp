/* cf-test
purpose = "Permit initialization during constant evaluation."
clauses = ["dcl.attr.indet", "basic.indet"]
mode = "run"
result = 42
years = [26]
*/
constexpr int f() {
  int n [[indeterminate]];
  n = 42;
  return n;
}
static_assert(f() == 42);
int main() { return f(); }
