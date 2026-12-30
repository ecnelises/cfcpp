/* cf-test
purpose = "Reject a pointer cast to an enumeration even with a wide underlying type."
clauses = ["expr.cast", "expr.reinterpret.cast"]
mode = "diagnose"
code = "E.cast.reinterpret"
*/
int x;
enum class E : unsigned long long {};
int main() {
  auto u = (E)&x; // cf-fail
  return 42;
}
