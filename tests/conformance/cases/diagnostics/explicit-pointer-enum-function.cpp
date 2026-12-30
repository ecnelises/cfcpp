/* cf-test
purpose = "Reject conversion of a function pointer to an enumeration."
clauses = ["expr.cast", "expr.reinterpret.cast"]
mode = "diagnose"
code = "E.cast.reinterpret"
*/
int f() { return 1; }
enum class E : unsigned long long {};
int main() {
  auto u = (E)f; // cf-fail
  return 42;
}
