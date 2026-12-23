/* cf-test
purpose = "Mutable members in a constexpr object can change at runtime."
clauses = ["expr.const","dcl.stc"]
mode = "run"
result = 42
*/
struct X {
  int n;
  mutable int m;
};
constexpr X q{42, 0};
static_assert(q.n == 42);
int main() {
  q.m = 2;
  return q.n + q.m - 2;
}
