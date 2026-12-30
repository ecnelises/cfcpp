/* cf-test
purpose = "Preserve pointer differences for references to class array elements."
clauses = ["dcl.ref"]
mode = "run"
result = 42
*/
struct R {
  int n;
};
constexpr R a[] = {{1}, {42}};
constexpr const auto &r = a[1];
static_assert(&r - a == 1);
int main() { return r.n; }
