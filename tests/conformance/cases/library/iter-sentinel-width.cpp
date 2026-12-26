/* cf-test
purpose = "A sentinel subtraction returning long satisfies the type requirement exactly on targets whose pointer difference type is long."
clauses = ["iterator.concept.sizedsentinel", "iterator.assoc.types"]
mode = "constexpr"
*/
#include <cstddef>
#include <iterator>
#include <type_traits>

struct Stop {
  const int *p;
  friend bool operator==(int *i, Stop s) { return i == s.p; }
  friend long operator-(int *i, Stop s) { return i - s.p; }
  friend long operator-(Stop s, int *i) { return s.p - i; }
};
static_assert(std::is_same_v<std::iter_difference_t<int *>, std::ptrdiff_t>);
static_assert(std::sentinel_for<Stop, int *>);
static_assert(std::sized_sentinel_for<Stop, int *> ==
              std::is_same_v<std::ptrdiff_t, long>);
