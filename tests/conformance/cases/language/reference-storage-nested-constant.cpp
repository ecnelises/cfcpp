/* cf-test
purpose = "Keep the reference elements of nested aggregates in every constant array element."
clauses = ["expr.const"]
mode = "run"
result = 42
*/
struct X {
  const int &r = 40;
};
struct R {
  X x;
  const int &y = 2;
};
constexpr R a[2]{};
static_assert(a[0].x.r + a[1].y == 42);
int main() { return a[1].x.r + a[0].y; }
