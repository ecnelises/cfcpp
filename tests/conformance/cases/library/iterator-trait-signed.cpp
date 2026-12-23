/* cf-test
purpose = "Integral subtraction determines a signed difference type"
clauses = ["incrementable.traits"]
mode = "constexpr"
*/
#include <iterator>
struct Count {
  unsigned long operator-(Count) const;
};
static_assert(std::is_same_v<std::iter_difference_t<unsigned>, int>);
static_assert(std::is_same_v<std::iter_difference_t<Count>, long>);
