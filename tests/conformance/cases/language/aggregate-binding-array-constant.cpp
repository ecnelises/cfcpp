/* cf-test
purpose = "Export different reference targets for two constexpr array elements."
clauses = ["expr.const"]
mode = "run"
result = 42
*/
struct R {
  const int &n;
};
constexpr R a[] = {{40}, {2}};
static_assert(a[0].n == 40 && a[1].n == 2);
int main() { return a[0].n + a[1].n; }
