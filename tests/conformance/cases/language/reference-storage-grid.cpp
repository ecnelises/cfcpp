/* cf-test
purpose = "Give different rows distinct constant targets for the same default initializer."
clauses = ["expr.const"]
mode = "run"
result = 42
*/
struct R {
  const int &n = 42;
};
constexpr R a[2][2]{};
static_assert(&a[0][1].n != &a[1][1].n);
int main() { return a[1][1].n; }
