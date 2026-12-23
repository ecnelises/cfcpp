/* cf-test
purpose = "A middle element determines the three-way comparison of arrays even when the last comparison would be reversed."
clauses = ["class.spaceship","class.compare.default"]
mode = "constexpr"
*/
#include <compare>
struct Key {
  int items[3];
  auto operator<=>(const Key &) const = default;
};
constexpr Key a{{1, 2, 4}}, b{{1, 3, 0}};
static_assert((a <=> b) == std::strong_ordering::less);
static_assert((b <=> a) == std::strong_ordering::greater);
static_assert((a <=> a) == std::strong_ordering::equal);
