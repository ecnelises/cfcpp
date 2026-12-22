/* cf-test
purpose = "Default comparison expands array members in index order and the synthesized equality agrees."
clauses = ["class.spaceship","class.eq","class.compare.default"]
mode = "constexpr"
*/
#include <compare>
struct Key {
  int items[3];
  auto operator<=>(const Key&) const = default;
};
constexpr Key a{{1,2,4}}, b{{1,3,0}};
static_assert(a<b && b>a && a!=b && a==a);
