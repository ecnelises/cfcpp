/* cf-test
purpose = "Reject conversion from a function pointer to the type of nullptr."
clauses = ["expr.reinterpret.cast", "expr.cast"]
mode = "diagnose"
code = "E.cast.reinterpret"
*/
int f() { return 1; }
using Null = decltype(nullptr);
int main() {
  auto u = (Null)f; // cf-fail
  return 42;
}
