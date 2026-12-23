/* cf-test
purpose = "Keep an overflowing user callback as the primary diagnostic site"
clauses = ["expr.pre","func.invoke"]
mode = "vm-ub"
code = "E.vm.ub.overflow"
*/
#include <functional>
int inc(int n) {
  return n + 1; // cf-fail
}
int main() { return std::invoke(inc, 2147483647); }
