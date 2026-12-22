/* cf-test
purpose = "A NaN operand is unordered, including with itself. Relational comparisons with zero are all false."
clauses = ["expr.spaceship","cmp.partialord"]
mode = "run"
result = 42
*/
#include <compare>
#include <limits>
int main() {
  double x=std::numeric_limits<double>::quiet_NaN();
  auto cmp=x<=>x;
  if(cmp!=std::partial_ordering::unordered || cmp==0) return 1;
  if(cmp<0 || cmp>0 || 0<=cmp || 0>=cmp || std::is_lt(cmp)) return 2;
  return std::is_neq(cmp) && (0<=>cmp)==cmp ? 42 : 3;
}
