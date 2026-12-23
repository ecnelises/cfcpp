/* cf-test
purpose = "Use the projection applied to the value type to compute the projected value"
clauses = ["projected"]
mode = "constexpr"
years = [26]
*/
#include <iterator>
struct P {
  double operator()(int &) const;
};
static_assert(std::same_as<std::projected_value_t<int *, P>, double>);
static_assert(
    std::same_as<std::iter_reference_t<std::projected<int *, P>>, double>);
