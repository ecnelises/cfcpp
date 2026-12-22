/* cf-test
purpose = "An explicitly requested strong ordering can synthesize three-way comparison from equality and less-than."
clauses = ["class.spaceship"]
mode = "constexpr"
*/
#include <compare>
struct Number {
  int n;
  constexpr bool operator==(const Number&) const = default;
  constexpr bool operator<(const Number& b) const { return n<b.n; }
};
struct Key {
  Number value;
  std::strong_ordering operator<=>(const Key&) const = default;
};
static_assert(Key{{1}}<Key{{2}});
static_assert(Key{{42}}==Key{{42}});
