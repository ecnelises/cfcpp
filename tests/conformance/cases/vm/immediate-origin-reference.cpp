/* cf-test
purpose = "Projecting the address of an immediate reference result cannot expose an adjacent member."
clauses = ["expr.const", "expr.add", "expr.unary.op"]
mode = "vm-ub"
code = "E.vm.ub.bounds"
*/
struct Pair {
  int n;
  int m;
};
constexpr Pair obj{41, 2};
consteval const int &get() { return obj.n; }
int main() {
  return *(&get() + 1); // cf-fail
}
