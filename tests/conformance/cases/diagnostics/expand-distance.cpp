/* cf-test
purpose = "Reject a distance depending on a runtime value"
clauses = ["stmt.expand"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
struct X {
  int a[2], n;
  constexpr int *begin() { return a; }
  constexpr int *end() { return a + n; } // cf-fail
};
void f(X x) {
  template for (int i : x) {}
}
