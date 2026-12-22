/* cf-test
purpose = "Pointers to elements of one array compare in increasing subscript order."
clauses = ["expr.spaceship"]
mode = "constexpr"
*/
#include <compare>
constexpr bool compare() {
  int a[3]{};
  return (a+2 <=> a) > 0 && (a <=> a+1) < 0;
}
static_assert(compare());
