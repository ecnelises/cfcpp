/* cf-test
purpose = "Follow a subaggregate reference in a constant assertion."
clauses = ["expr.const"]
mode = "run"
result = 42
*/
struct R {
  const int &n;
};
struct A {
  R r;
};
constexpr A a{{42}};
static_assert(a.r.n == 42);
int main() { return a.r.n; }
