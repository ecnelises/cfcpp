/* cf-test
purpose = "Reject an unused reference argument past a class array."
clauses = ["expr.const", "dcl.ref"]
mode = "diagnose"
code = "E.constexpr"
*/
struct C {
  int x;
};
constexpr int f(const C &) { return 42; }
constexpr C a[] = {{1}};
static_assert(f(a[1]) == 42); // cf-fail
int main() { return 0; }
