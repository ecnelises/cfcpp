/* cf-test
purpose = "Compute the sum of reference elements in a base and derived aggregate."
clauses = ["expr.const"]
mode = "run"
result = 42
*/
struct R {
  const int &n;
};
struct X : R {
  const int &m;
};
constexpr X x{{7}, 35};
static_assert(x.n + x.m == 42);
int main() { return x.n + x.m; }
