/* cf-test
purpose = "Three-way comparison evaluates each operand once and yields the expected strong ordering value."
clauses = ["expr.spaceship","cmp.strongord"]
mode = "run"
result = 42
*/
#include <compare>
int main() {
  int x=9, y=10;
  auto cmp=x++ <=> y++;
  if(x!=10 || y!=11) return 1;
  return cmp==std::strong_ordering::less && cmp<0 && 0>cmp && std::is_lt(cmp) ? 42 : 2;
}
