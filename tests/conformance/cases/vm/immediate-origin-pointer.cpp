/* cf-test
purpose = "The one-past result of an immediate invocation cannot read a neighboring field."
clauses = ["expr.const", "expr.add", "expr.unary.op"]
mode = "vm-ub"
code = "E.vm.ub.bounds"
*/
struct Pair {
  int n;
  int m;
};
constexpr Pair obj{41, 2};
consteval const int *limit() { return &obj.n + 1; }
int main() {
  return *limit(); // cf-fail
}
