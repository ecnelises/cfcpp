/* cf-test
purpose = "Do not apply the subscript exception to an explicit pointer dereference."
clauses = ["class.temporary", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct A {
  int a[2];
};
constexpr const int &v = *(A{{1, 42}}.a + 1); // cf-fail
int main() { return 42; }
