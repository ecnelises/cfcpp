/* cf-test
purpose = "Give two omitted reference owners distinct constant addresses."
clauses = ["expr.const"]
mode = "run"
result = 42
*/
struct R {
  const int &n = 42;
};
constexpr R a[2]{};
static_assert(a[0].n == 42);
static_assert(&a[0].n != &a[1].n);
int main() { return a[0].n; }
