/* cf-test
purpose = "Reject conversion from an object pointer to the type of nullptr."
clauses = ["expr.reinterpret.cast", "expr.cast"]
mode = "diagnose"
code = "E.cast.reinterpret"
*/
int x;
using Null = decltype(nullptr);
int main() {
  auto u = (Null)&x; // cf-fail
  return 42;
}
